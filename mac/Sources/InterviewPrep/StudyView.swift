import SwiftUI

struct StudyView: View {
    @Environment(AppModel.self) private var model
    @Bindable var session: StudySession

    var body: some View {
        VStack(spacing: 14) {
            topBar
            ScrollView {
                VStack(alignment: .leading, spacing: 14) {
                    switch session.phase {
                    case .finished: finished
                    case .front, .back: if let problem = session.problem { problemBody(problem) }
                    }
                }
                .frame(maxWidth: 760)
                .frame(maxWidth: .infinity)
            }
        }
        .padding(20)
        .navigationTitle(session.isMock ? "Mock interview" : "Study")
    }

    // MARK: Top bar

    private var topBar: some View {
        HStack(spacing: 12) {
            Text("\(min(session.index + 1, session.items.count))/\(session.items.count)")
                .font(Theme.mono)
                .foregroundStyle(Theme.ink3)
            Meter(value: Double(session.index) / Double(max(1, session.items.count)))
            if session.phase != .finished, let problem = session.problem {
                StudyClock(session: session, problem: problem)
            }
            Button(session.isMock ? "End mock" : "Exit") { model.exitSession() }
                .keyboardShortcut(.cancelAction)
        }
        .frame(maxWidth: 760)
        .frame(maxWidth: .infinity)
    }

    // MARK: Problem

    @ViewBuilder
    private func problemBody(_ problem: Problem) -> some View {
        if !session.isMock, problem.steps > 0, !(problem.rail ?? []).isEmpty {
            Rail(problem: problem).padding(.leading, 2)
        }
        if let moved = session.moved {
            HStack(spacing: 10) {
                Text(moved).foregroundStyle(Theme.ink2)
                if session.undoable != nil {
                    Button("Undo") { model.undoLast() }
                        .buttonStyle(.link)
                        .keyboardShortcut("z", modifiers: .command)
                }
            }
            .font(.system(size: 13))
        }

        VStack(alignment: .leading, spacing: 14) {
            front(problem)
            if session.phase == .back {
                Divider()
                back(problem)
                    .transition(.asymmetric(insertion: .opacity.combined(with: .offset(y: -6)), removal: .opacity))
            }
        }
        .frame(maxWidth: .infinity, minHeight: 240, alignment: .topLeading)
        .sheetStyle(padding: 24)

        if session.phase == .front {
            attemptRow
            revealButton
        } else {
            gradeButtons
        }
    }

    private var attemptRow: some View {
        HStack(spacing: 10) {
            Button("Paste attempt") { model.pasteAttempt() }
                .keyboardShortcut("v", modifiers: .command)
            Text(session.attemptNote ?? "⌘V, before you run your code")
                .font(Theme.label)
                .foregroundStyle(session.attemptNote == nil ? Theme.ink3 : Theme.ink2)
        }
    }

    @ViewBuilder
    private func front(_ problem: Problem) -> some View {
        if !session.isMock {
            HStack(spacing: 10) {
                SlotBadge(slot: problem.slot)
                Text(problem.level ?? "")
                if let box = problem.timebox { Text("\(box) min box") }
                if problem.premium == true { Text("Premium") }
            }
            .font(Theme.mono)
            .foregroundStyle(Theme.ink3)
        }
        (Text("\(String(problem.number))  ").font(.system(size: 15, design: .monospaced)).foregroundColor(Theme.ink3)
            + Text(problem.title).font(.system(size: 24, weight: .semibold)))
            .textSelection(.enabled)
        if let url = problem.url.flatMap(URL.init(string:)) {
            Link("Open on LeetCode ↗", destination: url).fontWeight(.semibold)
        }
        if session.phase == .front && !session.isMock {
            if session.hinted {
                Text((problem.patterns ?? []).map(\.name).joined(separator: ", "))
                    .font(.system(size: 13))
                    .foregroundStyle(Theme.ink2)
            } else {
                Button("Show the pattern (counts as a hint)") { session.hinted = true }
                    .buttonStyle(.link)
                    .font(.system(size: 13))
            }
        }
    }

    @ViewBuilder
    private func back(_ problem: Problem) -> some View {
        VStack(alignment: .leading, spacing: 12) {
            if let patterns = problem.patterns, !patterns.isEmpty {
                FlowLayout {
                    ForEach(patterns, id: \.self) { pattern in
                        Text(pattern.name)
                            .font(.system(size: 12.5))
                            .foregroundStyle(Theme.ink2)
                            .padding(.horizontal, 9)
                            .padding(.vertical, 2)
                            .overlay(RoundedRectangle(cornerRadius: 10).strokeBorder(Theme.line))
                    }
                }
            }
            labeled("Key idea", problem.idea)
            labeled("Watch out for", problem.pitfall)
            if let time = problem.time, !time.isEmpty {
                Text("Time \(time) · Space \(problem.space ?? "")").font(.system(size: 13, design: .monospaced))
            }
            if let why = problem.why, !why.isEmpty, problem.slot != "review" {
                Text(styledText(why)).font(.system(size: 13)).foregroundStyle(Theme.ink2)
            }
        }
    }

    @ViewBuilder
    private func labeled(_ title: String, _ text: String?) -> some View {
        if let text, !text.isEmpty {
            VStack(alignment: .leading, spacing: 3) {
                sectionLabel(title)
                Text(styledText(text)).font(.system(size: 15)).textSelection(.enabled)
            }
        }
    }

    private func sectionLabel(_ text: String) -> some View {
        Text(text.uppercased()).font(Theme.label).foregroundStyle(Theme.ink3)
    }

    private var revealButton: some View {
        VStack(alignment: .leading, spacing: 6) {
            Button { withAnimation(.easeOut(duration: 0.18)) { model.reveal() } } label: {
                revealLabel("I'm done, show notes")
            }
            .keyboardShortcut(.space, modifiers: [])
            .buttonStyle(.borderedProminent)
            .tint(Theme.ink)
            .controlSize(.large)

            HStack(spacing: 14) {
                Text("Space to show")
                    .font(Theme.label)
                    .foregroundStyle(Theme.ink3)
                Button("Never show this one") { model.hideCurrent() }
                    .buttonStyle(.link)
                    .font(.system(size: 12))
            }
        }
    }

    private func revealLabel(_ text: String) -> some View {
        Text(text).fontWeight(.semibold).frame(maxWidth: .infinity)
    }

    private var gradeButtons: some View {
        HStack(spacing: 10) {
            GradeButton(session: session, grade: "b", name: "Blue", note: "Clean, no help", key: "1")
            GradeButton(session: session, grade: "y", name: "Yellow", note: "Small hint or a slip", key: "2")
            GradeButton(session: session, grade: "r", name: "Red", note: "Wrong or no idea", key: "3")
        }
    }

    // MARK: Finished

    private var finished: some View {
        VStack(alignment: .leading, spacing: 12) {
            Text(session.isMock ? "Mock finished." : session.items.count > 1 ? "Queue cleared." : "Done.")
                .font(.system(size: 24, weight: .semibold))
            if session.items.count > 1 {
                Text("\(session.items.count) graded. Everything has its next check.")
                    .foregroundStyle(Theme.ink3)
            }
            if let moved = session.moved {
                HStack(spacing: 10) {
                    Text(moved).foregroundStyle(Theme.ink2)
                    if session.undoable != nil {
                        Button("Undo") { model.undoLast() }
                            .buttonStyle(.link)
                            .keyboardShortcut("z", modifiers: .command)
                    }
                }
            }
            Button("Back to Today") { model.exitSession() }
                .buttonStyle(.borderedProminent)
                .tint(Theme.ink)
                .keyboardShortcut(.defaultAction)
        }
        .frame(maxWidth: .infinity, alignment: .leading)
        .sheetStyle(padding: 24)
    }
}

private struct GradeButton: View {
    @Environment(AppModel.self) private var model
    let session: StudySession
    let grade, name, note, key: String
    @State private var hovering = false

    var body: some View {
        Button { model.pick(grade: grade) } label: {
            VStack(alignment: .leading, spacing: 1) {
                HStack {
                    Text(name).font(.system(size: 15, weight: .semibold))
                    Spacer()
                    Text(key)
                        .font(.system(size: 11, design: .monospaced))
                        .foregroundStyle(Theme.ink2)
                        .padding(.horizontal, 4)
                        .overlay(RoundedRectangle(cornerRadius: 4).strokeBorder(Theme.line))
                }
                Text(note).font(.system(size: 12.5)).foregroundStyle(Theme.ink3)
            }
            .padding(.horizontal, 14)
            .padding(.vertical, 11)
            .frame(maxWidth: .infinity, alignment: .leading)
            .background(hovering ? Theme.softColor(grade: grade) : Theme.sheet)
            .overlay(alignment: .bottom) {
                Rectangle().fill(Theme.color(grade: grade)).frame(height: 3)
            }
            .clipShape(RoundedRectangle(cornerRadius: 9))
            .overlay(RoundedRectangle(cornerRadius: 9)
                .strokeBorder(hovering ? Theme.color(grade: grade) : Theme.line))
            .contentShape(Rectangle())
        }
        .buttonStyle(.plain)
        .keyboardShortcut(KeyEquivalent(Character(key)), modifiers: [])
        .onHover { hovering = $0 }
    }
}

private struct StudyClock: View {
    let session: StudySession
    let problem: Problem

    var body: some View {
        TimelineView(.periodic(from: .now, by: 1)) { context in
            let reading = reading(at: context.date)
            Text(reading.text)
                .font(.system(size: 15, weight: .semibold, design: .monospaced))
                .foregroundStyle(reading.over ? Theme.redText : Theme.ink)
        }
    }

    private func reading(at now: Date) -> (text: String, over: Bool) {
        if let ends = session.mockEnds {
            let left = ends.timeIntervalSince(now)
            return (format(left), left <= 0)
        }
        let spent = now.timeIntervalSince(session.started)
        return (format(spent), spent > Double((problem.timebox ?? 25) * 60))
    }

    private func format(_ seconds: Double) -> String {
        let total = max(0, Int(seconds))
        return String(format: "%02d:%02d", total / 60, total % 60)
    }
}
