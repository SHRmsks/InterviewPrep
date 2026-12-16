import SwiftUI

/// Which client runs the coach when you press "Review now". Chosen in Settings.
enum CoachProvider: String, CaseIterable, Identifiable {
    case claude
    case antigravity

    var id: String { rawValue }

    var displayName: String {
        switch self {
        case .claude: return "Claude"
        case .antigravity: return "Antigravity"
        }
    }

    var buttonHelp: String {
        switch self {
        case .claude: return "Runs Claude on your saved code. It uses your Claude plan."
        case .antigravity: return "Runs Antigravity on your saved code. It uses your Antigravity account."
        }
    }

    var settingsDetail: String {
        switch self {
        case .claude:
            return "Runs Claude Code in the background with your Claude plan. Its sign-in is separate from the Claude app's."
        case .antigravity:
            return "Runs the Antigravity CLI (agy) in the background with your Antigravity account. You can also ask Antigravity directly in chat once the MCP server is connected."
        }
    }

    static let storageKey = "coachProvider"

    static func load() -> CoachProvider {
        UserDefaults.standard.string(forKey: storageKey).flatMap(CoachProvider.init(rawValue:)) ?? .claude
    }
}

/// One review, run on its own: either Claude Code or the Antigravity CLI with
/// the InterviewPrep MCP tools. It only ever starts because you pressed the button.
enum Reviewer {
    struct Failure: LocalizedError {
        let message: String
        var errorDescription: String? { message }
    }

    /// Claude Code has no working sign-in of its own on this Mac. That one is
    /// separate from the Claude app's, so the app may still be signed in.
    struct SignInNeeded: Error {}

    /// One line of Claude Code's output. The last one, of type "result", holds the
    /// answer. A request that was turned away has a line before it that says why.
    private struct ClaudeLine: Decodable {
        let type: String
        let error: String?
        let result: String?
        let isError: Bool?

        enum CodingKeys: String, CodingKey {
            case type, error, result
            case isError = "is_error"
        }
    }

    private struct AntigravityReply: Decodable {
        let status: String?
        let response: String?
        let result: String?
        let error: String?
    }

    private static let prompt = "Review what's waiting, even if it's fewer than ten. Write your summary as short "
        + "paragraphs and bullet lists, with no tables or headings."
    private static let chatPrompt = "Review what's waiting in InterviewPrep, even if it's fewer than ten."
    private static let tools = ["profile_read", "topics_list", "batch_pending", "judgements_search",
                                "judgement_write", "judgement_drop", "batch_commit"]
    private static let timeLimit: TimeInterval = 15 * 60

    /// Sonnet caught the same planted bugs as Fable in live tests, at about a
    /// tenth of the cost: $0.12 against $1.10 for a review of five problems.
    private static let claudeModel = "sonnet"

    /// A new Code chat in the Claude app with the request already typed. It runs on
    /// the app's own sign-in and whichever model is picked there. Claude never sends
    /// a link's text by itself, so nothing is spent until you press send. The chat
    /// needs the server connected once, as the README shows.
    static var chatLink: URL? {
        var link = URLComponents(string: "claude://code/new")
        link?.queryItems = [URLQueryItem(name: "q", value: chatPrompt)]
        return link?.url
    }

    /// Returns what the model has to say. Runs for a minute or two, off the main
    /// thread. If it stops early, whatever it judged is already saved and the rest
    /// stays waiting, so nothing needs undoing.
    static func run(provider: CoachProvider) async throws -> String {
        guard let server = serverExecutable(), let resources = Storage.resourcesFile else {
            throw Failure(message: "The coach server is missing from the app.")
        }
        switch provider {
        case .claude:
            return try await runClaude(server: server, resources: resources)
        case .antigravity:
            return try await runAntigravity(server: server, resources: resources)
        }
    }

    private static func runClaude(server: URL, resources: URL) async throws -> String {
        guard let claude = ClaudeCode.executable() else {
            throw Failure(message: "Claude Code isn't installed on this Mac, so the review can't start.")
        }
        let config: [String: Any] = ["mcpServers": ["interviewprep": [
            "type": "stdio", "command": server.path,
            "args": ["--state", Storage.stateFile.path, "--resources", resources.standardizedFileURL.path, "mcp"],
        ]]]

        let output = try await Program.run(claude, [
            "-p", prompt,
            "--model", claudeModel,
            "--mcp-config", String(decoding: try JSONSerialization.data(withJSONObject: config), as: UTF8.self),
            "--strict-mcp-config",
            "--tools", "",
            "--allowedTools", tools.map { "mcp__interviewprep__\($0)" }.joined(separator: ","),
            "--output-format", "stream-json", "--verbose",
            "--no-session-persistence",
            "--setting-sources", "",
        ], in: Storage.directory, timeLimit: timeLimit)

        let decoder = JSONDecoder()
        let lines = output.out.split(separator: UInt8(ascii: "\n"))
            .compactMap { try? decoder.decode(ClaudeLine.self, from: $0) }
        guard let reply = lines.last(where: { $0.type == "result" }), let text = reply.result else {
            throw Failure(message: "Claude Code stopped before the review finished.")
        }
        guard reply.isError == true else { return text }
        // The wording changes from version to version and the status code can be
        // missing, so neither is read here. A request turned away costs nothing.
        if lines.contains(where: { $0.error == "authentication_failed" }) { throw SignInNeeded() }
        throw Failure(message: text)
    }

    private static func runAntigravity(server: URL, resources: URL) async throws -> String {
        guard let agy = antigravityExecutable() else {
            throw Failure(message: "Antigravity CLI (agy) isn't installed on this Mac, so the review can't start. "
                + "Install it from antigravity.google, or ask Antigravity directly in chat once the MCP server is added.")
        }
        let workspace = try makeAntigravityWorkspace(server: server, resources: resources)
        defer { try? FileManager.default.removeItem(at: workspace) }

        // Keep `-p` last so every preceding flag is parsed as a CLI option rather than part of the prompt.
        let output = try await Program.run(agy, [
            "--output-format", "json",
            "--dangerously-skip-permissions",
            "--sandbox",
            "-p", prompt,
        ], in: workspace, timeLimit: timeLimit)

        if let reply = decodeAntigravityReply(output.out) {
            let statusFailed = reply.status.map { $0.uppercased() != "SUCCESS" } ?? false
            let hasError = reply.error.map { !$0.trimmingCharacters(in: .whitespacesAndNewlines).isEmpty } ?? false
            if statusFailed || hasError {
                let detail = reply.error ?? reply.response ?? reply.result
                    ?? "Antigravity stopped before the review finished."
                throw Failure(message: detail)
            }
            if let text = reply.response ?? reply.result,
               !text.trimmingCharacters(in: .whitespacesAndNewlines).isEmpty {
                return text
            }
        }

        let outText = String(decoding: output.out, as: UTF8.self).trimmingCharacters(in: .whitespacesAndNewlines)
        if output.status == 0 && !outText.isEmpty { return outText }
        let errText = output.errorMessage
        let detail = !errText.isEmpty ? errText : (!outText.isEmpty ? outText : "Antigravity stopped before the review finished.")
        throw Failure(message: detail)
    }

    /// Stages a clean empty workspace with an Antigravity plugin pointing at this
    /// app's exact MCP server, state file and resources, so `agy` connects without
    /// touching any project files.
    private static func makeAntigravityWorkspace(server: URL, resources: URL) throws -> URL {
        let files = FileManager.default
        let root = files.temporaryDirectory.appendingPathComponent("interviewprep-agy-\(UUID().uuidString)", isDirectory: true)
        let pluginDir = root.appendingPathComponent(".agents/plugins/interviewprep", isDirectory: true)
        let rulesDir = root.appendingPathComponent(".agents/rules", isDirectory: true)
        try files.createDirectory(at: pluginDir, withIntermediateDirectories: true)
        try files.createDirectory(at: rulesDir, withIntermediateDirectories: true)

        let manifest = try JSONSerialization.data(withJSONObject: ["name": "interviewprep"])
        try manifest.write(to: pluginDir.appendingPathComponent("plugin.json"))

        let config: [String: Any] = ["mcpServers": ["interviewprep": [
            "command": server.path,
            "args": ["--state", Storage.stateFile.path, "--resources", resources.standardizedFileURL.path, "mcp"],
        ]]]
        let configData = try JSONSerialization.data(withJSONObject: config, options: [.prettyPrinted])
        try configData.write(to: pluginDir.appendingPathComponent("mcp_config.json"))

        let rules = """
        You are running an InterviewPrep coach review.
        Use only the `interviewprep` MCP server tools (\(tools.joined(separator: ", "))).
        Do not run shell commands or read or write files directly.
        """
        try rules.write(to: rulesDir.appendingPathComponent("AGENTS.md"), atomically: true, encoding: .utf8)
        return root
    }

    private static func decodeAntigravityReply(_ data: Data) -> AntigravityReply? {
        if let direct = try? JSONDecoder().decode(AntigravityReply.self, from: data) { return direct }
        guard let text = String(data: data, encoding: .utf8),
              let start = text.firstIndex(of: "{"),
              let end = text.lastIndex(of: "}"),
              start < end else { return nil }
        return try? JSONDecoder().decode(AntigravityReply.self, from: Data(text[start...end].utf8))
    }

    /// The usual install spots for the Antigravity CLI (`agy`), then `PATH`.
    private static func antigravityExecutable() -> URL? {
        let files = FileManager.default
        let home = files.homeDirectoryForCurrentUser
        var candidates = [
            home.appendingPathComponent(".local/bin/agy"),
            URL(fileURLWithPath: "/opt/homebrew/bin/agy"),
            URL(fileURLWithPath: "/usr/local/bin/agy"),
            home.appendingPathComponent(".gemini/antigravity/bin/agy"),
        ]
        if let pathEnv = ProcessInfo.processInfo.environment["PATH"] {
            for dir in pathEnv.split(separator: ":") where !dir.isEmpty {
                candidates.append(URL(fileURLWithPath: String(dir)).appendingPathComponent("agy"))
            }
        }
        return candidates.first { files.isExecutableFile(atPath: $0.path) }
    }

    /// The server inside the app. `swift run` has no bundle, so it falls back to
    /// the project's build folder.
    private static func serverExecutable() -> URL? {
        let candidates = [Bundle.main.bundleURL.appendingPathComponent("Contents/Helpers/interviewprep"),
                          URL(fileURLWithPath: "build/interviewprep").standardizedFileURL]
        return candidates.first { FileManager.default.isExecutableFile(atPath: $0.path) }
    }
}

/// The coach's line on Today. Counting what's waiting costs nothing: nothing goes
/// to a model until you press the button.
struct ReviewBar: View {
    @Environment(AppModel.self) private var model

    private var status: String {
        if model.reviewRunning { return "Reading your code with \(model.coachProvider.displayName). This takes a minute or two." }
        if signingIn { return "Finish the sign-in in your browser." }
        if model.reviewInClaude { return "This opened in the Claude app. Press send there." }
        let waiting = model.reviewWaiting, batch = model.reviewBatch
        if waiting == 0 { return "Nothing waiting for review." }
        if needsSignIn { return "\(waiting) waiting. Claude Code needs you to sign in again." }
        if waiting > batch { return "\(waiting) problems waiting. One review takes \(batch)." }
        if waiting == batch { return "\(batch) problems are ready." }
        return "\(waiting) of \(batch) ready. You can review early."
    }

    var body: some View {
        HStack(spacing: 14) {
            Text("Coach").font(.system(size: 16, weight: .bold))
            Text(status).foregroundStyle(Theme.ink2)
            Spacer()
            if model.reviewRunning || signingIn { ProgressView().controlSize(.small) }
            if model.hasLastReview { Button("Last review") { model.openLastReview() } }
            if signingIn {
                Button("Cancel") { model.cancelClaudeSignIn() }
            } else if needsSignIn {
                Button("Use the Claude app") { model.reviewInClaudeApp() }
                    .help("Opens a chat in the Claude app with the request typed. It uses the app's own sign-in.")
                Button("Sign in") { model.signInToClaude() }
                    .buttonStyle(.borderedProminent).tint(Theme.ink)
                    .help("Opens Claude's sign-in page in your browser. Then press Review now.")
            } else if model.reviewWaiting >= model.reviewBatch {
                reviewButton.buttonStyle(.borderedProminent).tint(Theme.ink)
            } else {
                reviewButton
            }
        }
        .sheetStyle()
        .task { if model.coachProvider == .claude, model.claudeSignIn == .unknown { model.checkClaudeSignIn() } }
    }

    private var signingIn: Bool { model.coachProvider == .claude && model.claudeSignIn == .waiting }

    private var needsSignIn: Bool {
        model.coachProvider == .claude && model.claudeSignIn == .needed && model.reviewWaiting > 0
    }

    private var reviewButton: some View {
        Button("Review now") { model.startReview() }
            .disabled(model.reviewRunning || model.reviewWaiting == 0)
            .help(model.coachProvider.buttonHelp)
    }
}

struct ReviewSheet: View {
    @Environment(AppModel.self) private var model
    let text: String

    private var rendered: AttributedString {
        let options = AttributedString.MarkdownParsingOptions(interpretedSyntax: .inlineOnlyPreservingWhitespace)
        return (try? AttributedString(markdown: text, options: options)) ?? AttributedString(text)
    }

    var body: some View {
        VStack(alignment: .leading, spacing: 14) {
            Text("Your review").font(.system(size: 20, weight: .bold))
            ScrollView {
                Text(rendered)
                    .font(.system(size: 14))
                    .lineSpacing(3)
                    .textSelection(.enabled)
                    .frame(maxWidth: .infinity, alignment: .leading)
            }
            HStack {
                Spacer()
                Button("Done") { model.reviewText = nil }
                    .buttonStyle(.borderedProminent)
                    .tint(Theme.ink)
                    .keyboardShortcut(.defaultAction)
            }
        }
        .padding(24)
        .frame(width: 640, height: 520)
    }
}
