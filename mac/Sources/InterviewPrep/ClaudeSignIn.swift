import SwiftUI

/// Claude Code's own sign-in on this Mac. It's separate from the Claude app's, and
/// it ends after a set time, so the app can renew it.
enum ClaudeSignIn: Equatable {
    case unknown
    case signedIn(email: String?, ends: Date?)
    case needed    // signed out, or the sign-in ran out
    case waiting   // the sign-in page is open in your browser
}

enum ClaudeCode {
    struct Failure: LocalizedError {
        let message: String
        var errorDescription: String? { message }
    }

    private struct Status: Decodable {
        let loggedIn: Bool
        let email: String?
        let loginExpiresAt: String?
    }

    private static let signInTimeLimit: TimeInterval = 10 * 60

    /// What Claude Code says about its sign-in. No model is asked, so it costs
    /// nothing. It can't tell a token the server has dropped: only a review can.
    static func signInStatus() async -> ClaudeSignIn {
        guard let claude = executable(),
              let output = try? await Program.run(claude, ["auth", "status", "--json"], timeLimit: 20),
              let status = try? JSONDecoder().decode(Status.self, from: output.out) else { return .unknown }
        guard status.loggedIn else { return .needed }
        let format = Date.ISO8601FormatStyle(includingFractionalSeconds: true)
        return .signedIn(email: status.email, ends: status.loginExpiresAt.flatMap { try? format.parse($0) })
    }

    /// Claude Code opens the sign-in page in your browser and waits for the answer.
    /// It keeps the result in your Keychain: nothing secret passes through this app.
    static func signIn() async throws {
        guard let claude = executable() else {
            throw Failure(message: "Claude Code isn't installed on this Mac, so there's nothing to sign in to.")
        }
        let output = try await Program.run(claude, ["auth", "login", "--claudeai"], timeLimit: signInTimeLimit)
        try Task.checkCancellation()
        guard output.status == 0 else {
            throw Failure(message: output.errorMessage.isEmpty
                ? "The sign-in wasn't finished in your browser."
                : output.errorMessage)
        }
    }

    /// The usual install spots, then the copy the Claude desktop app keeps in a
    /// folder per version, newest first.
    static func executable() -> URL? {
        let files = FileManager.default
        let home = files.homeDirectoryForCurrentUser
        let usual = [home.appendingPathComponent(".claude/local/claude"),
                     URL(fileURLWithPath: "/opt/homebrew/bin/claude"),
                     URL(fileURLWithPath: "/usr/local/bin/claude")]
        if let found = usual.first(where: { files.isExecutableFile(atPath: $0.path) }) { return found }

        let root = home.appendingPathComponent("Library/Application Support/Claude/claude-code")
        let versions = (try? files.contentsOfDirectory(atPath: root.path)) ?? []
        for version in versions.sorted(by: { $0.compare($1, options: .numeric) == .orderedDescending }) {
            let folder = root.appendingPathComponent(version)
            for build in (try? files.contentsOfDirectory(atPath: folder.path)) ?? [] {
                let candidate = folder.appendingPathComponent("\(build)/claude.app/Contents/MacOS/claude")
                if files.isExecutableFile(atPath: candidate.path) { return candidate }
            }
        }
        return nil
    }
}

/// The sign-in's line in Settings. It's offered even while you're signed in,
/// because Claude Code can't always tell that a sign-in has stopped working.
struct ClaudeSignInRow: View {
    @Environment(AppModel.self) private var model

    /// Claude Code says a sign-in can end up to three days before the date it gives.
    private static let earliest: TimeInterval = -3 * 24 * 60 * 60

    private var status: String {
        switch model.claudeSignIn {
        case .unknown: return "Not known yet."
        case .needed: return "Signed out, or the sign-in ran out."
        case .waiting: return "Finish the sign-in in your browser."
        case .signedIn(let email, let ends):
            var text = "Signed in"
            if let email { text += " as \(email)" }
            if let ends {
                let day = ends.addingTimeInterval(Self.earliest)
                text += ", until about \(day.formatted(.dateTime.month(.abbreviated).day()))"
            }
            return text + "."
        }
    }

    var body: some View {
        HStack {
            VStack(alignment: .leading, spacing: 2) {
                Text("Claude Code sign-in")
                Text(status).font(.callout).foregroundStyle(.secondary)
            }
            Spacer()
            switch model.claudeSignIn {
            case .waiting:
                ProgressView().controlSize(.small)
                Button("Cancel") { model.cancelClaudeSignIn() }
            case .signedIn:
                Button("Sign in again…") { model.signInToClaude() }.disabled(model.reviewRunning)
            case .needed, .unknown:
                Button("Sign in…") { model.signInToClaude() }.disabled(model.reviewRunning)
            }
        }
        .task { model.checkClaudeSignIn() }
    }
}
