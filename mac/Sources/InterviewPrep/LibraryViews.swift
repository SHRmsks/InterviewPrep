import SwiftUI

// MARK: Library

struct LibraryView: View {
    @Environment(AppModel.self) private var model
    @State private var section = ""   // "" for both sections
    @State private var status = ""
    @State private var pattern = ""
    @State private var mine = false
    @State private var search = ""
    @State private var limit = 100
    @State private var rows: [Problem] = []
    @State private var total = 0

    var body: some View {
        VStack(spacing: 0) {
            HStack(spacing: 10) {
                Picker("Section", selection: $section) {
                    Text("All").tag("")
                    Text(SectionName.title(SectionName.top150)).tag(SectionName.top150)
                    Text("Other").tag(SectionName.code)
                }
                .pickerStyle(.segmented)
                .labelsHidden()
                .fixedSize()

                Toggle("My list", isOn: $mine).toggleStyle(.button)

                Picker("Status", selection: $status) {
                    Text("Any status").tag("")
                    Text("Due now").tag("due")
                    Text("New").tag("new")
                    Text("Red").tag("red")
                    Text("Yellow").tag("yellow")
                    Text("Blue").tag("blue")
                    Text("Gone").tag("retired")
                }
                .labelsHidden()
                .frame(maxWidth: 130)

                Picker("Pattern", selection: $pattern) {
                    Text("Any pattern").tag("")
                    ForEach(model.facets?.patterns ?? []) { Text($0.name).tag($0.slug) }
                }
                .labelsHidden()
                .frame(maxWidth: 210)
                Spacer()
            }
            .padding(.horizontal, 20)
            .padding(.vertical, 12)
            Divider()
            List {
                ForEach(rows) { problem in
                    LibraryRow(problem: problem)
                        .listRowSeparatorTint(Theme.line2)
                }
                if rows.count < total {
                    Button("Show more") { limit = min(500, limit + 100) }
                        .frame(maxWidth: .infinity)
                }
            }
            .listStyle(.plain)
            .scrollContentBackground(.hidden)
            HStack {
                Text("\(rows.count) of \(total)").font(.system(size: 12.5)).foregroundStyle(Theme.ink3)
                Spacer()
            }
            .padding(.horizontal, 20)
            .padding(.vertical, 7)
        }
        .navigationTitle("Library")
        .searchable(text: $search, placement: .toolbar, prompt: "Title or number")
        .task(id: query) { reload() }
        .onChange(of: model.dataVersion) { reload() }
    }

    private var query: String { "\(section)|\(status)|\(pattern)|\(mine)|\(search)|\(limit)" }

    private func reload() {
        var request: [String: Any] = ["cmd": "library", "section": section, "status": status, "q": search,
                                      "limit": limit, "curated": mine]
        if !pattern.isEmpty { request["pattern"] = pattern }
        if let reply = model.send(request, as: LibraryReply.self) {
            rows = reply.rows
            total = reply.total
        }
    }
}

private struct LibraryRow: View {
    @Environment(AppModel.self) private var model
    let problem: Problem

    private var due: (text: String, now: Bool) {
        switch problem.track {
        case "new": return ("New", false)
        case "retired": return ("Gone", false)
        default:
            let days = problem.dueIn ?? 0
            if days < 0 { return ("Due, waited \(-days)d", true) }
            if days == 0 { return ("Due", true) }
            return ("In \(days)d", false)
        }
    }

    var body: some View {
        HStack(spacing: 12) {
            TrackDot(track: problem.track)
            Button { model.open(id: problem.id) } label: {
                title.frame(maxWidth: .infinity, alignment: .leading).contentShape(Rectangle())
            }
            .buttonStyle(.plain)
            if let level = problem.level {
                Text(level.uppercased())
                    .font(Theme.label)
                    .foregroundStyle(Theme.ink3)
                    .frame(width: 58, alignment: .leading)
            }
            Text(due.text)
                .font(Theme.mono)
                .foregroundStyle(due.now ? Theme.redText : Theme.ink2)
                .frame(width: 112, alignment: .leading)
            HStack(spacing: 4) {
                ForEach(["b", "y", "r"], id: \.self) { grade in
                    miniButton(grade)
                }
                Group {
                    if problem.doneToday != nil {
                        Button { model.quickUndo(id: problem.id) } label: { Image(systemName: "arrow.uturn.backward") }
                            .buttonStyle(.plain)
                            .foregroundStyle(Theme.ink3)
                            .help("Undo today's grade")
                    } else {
                        Color.clear
                    }
                }
                .frame(width: 18)
            }
        }
        .padding(.vertical, 2)
    }

    private var title: some View {
        HStack(alignment: .firstTextBaseline, spacing: 0) {
            // String(...) because a number put straight into Text gets a thousands comma.
            Text(String(problem.number)).font(Theme.mono).foregroundColor(Theme.ink3).frame(width: 42, alignment: .leading)
            Text(problem.title).fontWeight(.medium)
            if problem.premium == true {
                Text("Premium").font(Theme.label).foregroundStyle(Theme.ink3).padding(.leading, 8)
            }
        }
    }

    private func miniButton(_ grade: String) -> some View {
        let on = problem.doneToday == grade
        return Button { model.quickGrade(id: problem.id, grade: grade) } label: {
            Text(grade.uppercased())
                .font(.system(size: 12, weight: .semibold, design: .monospaced))
                .foregroundStyle(on ? Theme.ink : Theme.ink2)
                .frame(width: 27, height: 24)
                .background(on ? Theme.softColor(grade: grade) : Theme.sheet)
                .overlay(alignment: .bottom) { Rectangle().fill(Theme.color(grade: grade)).frame(height: 2) }
                .clipShape(RoundedRectangle(cornerRadius: 6))
                .overlay(RoundedRectangle(cornerRadius: 6).strokeBorder(on ? Theme.color(grade: grade) : Theme.line))
        }
        .buttonStyle(.plain)
        .accessibilityLabel("Grade \(grade.uppercased())")
    }
}

// MARK: Insights

struct InsightsView: View {
    @Environment(AppModel.self) private var model
    @State private var data: Insights?

    var body: some View {
        ScrollView {
            VStack(alignment: .leading, spacing: 16) {
                if let data {
                    if data.graded == 0 {
                        Text("Grade a few problems. Your patterns show up here.")
                            .foregroundStyle(Theme.ink3)
                            .frame(maxWidth: .infinity, alignment: .leading)
                            .sheetStyle()
                    } else {
                        content(data)
                    }
                }
            }
            .padding(20)
            .frame(maxWidth: 1040)
            .frame(maxWidth: .infinity)
        }
        .navigationTitle("Insights")
        .task(id: model.dataVersion) { data = model.send(["cmd": "insights"], as: Insights.self) }
    }

    @ViewBuilder
    private func content(_ data: Insights) -> some View {
        if !data.notes.isEmpty {
            VStack(alignment: .leading, spacing: 7) {
                ForEach(data.notes) { note in
                    HStack(alignment: .firstTextBaseline, spacing: 10) {
                        RoundedRectangle(cornerRadius: 2)
                            .fill(note.kind == "memorize" ? Theme.red : Theme.ink3)
                            .frame(width: 8, height: 8)
                        Text(note.text).font(.system(size: 15))
                    }
                }
            }
            .frame(maxWidth: .infinity, alignment: .leading)
            .sheetStyle()
        }

        panel("What your judged code shows most") {
            if data.needs.isEmpty {
                Text("Your coach fills this in after it reviews code you saved before running it.")
                    .foregroundStyle(Theme.ink3)
            } else {
                ForEach(data.needs) { need in
                    VStack(spacing: 3) {
                        HStack {
                            Text(need.label)
                            Spacer()
                            Text("\(Int((need.share * 100).rounded()))%").font(Theme.mono)
                        }
                        Meter(value: need.share, color: Theme.ink)
                    }
                }
            }
        }

        panel("Patterns, pass rate by kind of attempt") {
            Grid(alignment: .leading, horizontalSpacing: 18, verticalSpacing: 7) {
                GridRow {
                    ForEach(["Pattern", "New face", "Review", "Seen"], id: \.self) { title in
                        Text(title.uppercased()).font(Theme.label).foregroundStyle(Theme.ink3)
                    }
                }
                ForEach(data.patterns) { row in
                    Divider().overlay(Theme.line2)
                    GridRow {
                        HStack(spacing: 6) {
                            Text(row.name).fontWeight(.medium)
                            if row.memorizing {
                                Text("Memorizing")
                                    .font(.system(size: 10.5, weight: .medium, design: .monospaced))
                                    .foregroundStyle(Theme.redText)
                                    .padding(.horizontal, 5)
                                    .overlay(RoundedRectangle(cornerRadius: 4).strokeBorder(Theme.redText))
                            }
                        }
                        rate(row.cold)
                        rate(row.review)
                        Text("\(row.seen)/\(row.total)").font(Theme.mono).foregroundStyle(Theme.ink2)
                    }
                }
            }
        }
    }

    private func panel<Content: View>(_ title: String, @ViewBuilder content: () -> Content) -> some View {
        VStack(alignment: .leading, spacing: 9) {
            Text(title.uppercased()).font(Theme.label).foregroundStyle(Theme.ink3)
            content()
        }
        .font(.system(size: 14))
        .frame(maxWidth: .infinity, alignment: .leading)
        .sheetStyle()
    }

    @ViewBuilder
    private func rate(_ evidence: Evidence) -> some View {
        if let value = evidence.rate {
            HStack(spacing: 7) {
                Meter(value: value).frame(width: 40)
                Text("\(Int((value * 100).rounded()))%").font(Theme.mono).foregroundStyle(Theme.ink2)
            }
            .help("From \(String(format: "%.1f", evidence.n)) weighted attempts")
        } else {
            Text("–").foregroundStyle(Theme.ink3)
        }
    }
}
