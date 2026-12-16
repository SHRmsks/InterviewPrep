import Foundation

// What the core sends back. Field names match the JSON from core/engine.cpp.

struct Envelope: Decodable {
    let ok: Bool
    let error: String?
    let dirty: Bool?
}

struct Counts: Decodable {
    let new, red, yellow, blue, retired, due: Int
    var started: Int { red + yellow + blue + retired }
}

/// How far the current pass over the Top Interview 150 has come.
struct ListProgress: Decodable {
    let total, goneOver, left, pass: Int
    /// Every problem has been gone over, so the next pass can start.
    let canReset: Bool
}

/// One section's queue. The section you aren't working in is blocked: it sends
/// no items, only how many new problems wait in it and how many checks are due.
struct Lane: Decodable {
    let items: [Problem]
    let done, total, overflow: Int
    let counts: Counts
    let blocked: Bool
    let waiting: Int
    var list: ListProgress?   // the Top Interview 150 only
}

/// The two sections, by the names the core uses.
enum SectionName {
    static let code = "code"
    static let top150 = "top150"

    static func title(_ section: String) -> String {
        section == top150 ? "Top Interview 150" : "Other problems"
    }
}

struct Today: Decodable {
    let date: String
    let day: Int
    /// The section you are working in.
    let section: String
    let code: Lane
    let top150: Lane

    var lane: Lane { section == SectionName.top150 ? top150 : code }
    var blockedSection: String { section == SectionName.top150 ? SectionName.code : SectionName.top150 }
    var blockedLane: Lane { section == SectionName.top150 ? code : top150 }
}

struct PatternRef: Decodable, Hashable {
    let slug, name: String
}

struct HistoryEntry: Decodable, Hashable {
    let date, grade: String
}

/// One check on a problem's way out, and its gap, such as "10-20d".
struct RailStop: Decodable, Hashable {
    let track, gap: String
}

struct Problem: Decodable, Identifiable, Hashable {
    let id, title, track: String
    /// The section it belongs to: "top150" when it is on that list, else "code".
    let section: String
    let number: Int
    let step, steps, attempts: Int
    let position, next: String
    var dueIn: Int?
    var doneToday: String?
    var rail: [RailStop]?
    var railAt: Int?

    var level: String?
    var premium: Bool?
    var url: String?

    // Queue position
    var slot: String?
    var why: String?

    // Full detail, from the "problem" command
    var timebox: Int?
    var idea, pitfall, time, space: String?
    var patterns: [PatternRef]?
    var history: [HistoryEntry]?
}

struct ProblemReply: Decodable { let problem: Problem }
struct MockReply: Decodable { let minutes: Int; let items: [Problem] }
struct LibraryReply: Decodable { let total: Int; let rows: [Problem] }

struct GradeReply: Decodable {
    let before, after, next: String
}

struct AttemptReply: Decodable {
    let stem, ext, note: String
    let block: String   // what to append to the day's file; empty when nothing is new
}

struct Rules: Decodable {
    let judgementsFile, oldJudgementsFile, lastReviewFile: String
}

struct OverviewReply: Decodable {
    let pending, batchSize: Int

    enum CodingKeys: String, CodingKey {
        case pending
        case batchSize = "batch_size"
    }
}

struct PatternInfo: Decodable, Identifiable {
    let slug, name: String
    let algo: Bool
    var id: String { slug }
}

struct CompanyInfo: Decodable, Identifiable {
    let slug, name: String
    var id: String { slug }
}

struct Facets: Decodable {
    let patterns: [PatternInfo]
    let companies: [CompanyInfo]
}

struct Evidence: Decodable {
    let n: Double
    let rate: Double?
}

struct PatternRow: Decodable, Identifiable {
    let slug, name: String
    let attempts, seen, total: Int
    let mastery: Double
    let cold, review: Evidence
    let memorizing: Bool
    var id: String { slug }
}

/// One thing your judged code shows: a flaw, or the thinking side, and its share of all the signs.
struct NeedRow: Decodable, Identifiable {
    let slug, label: String
    let share: Double
    var count: Int?
    var id: String { slug }
}

struct NoteRow: Decodable, Identifiable {
    let kind, text: String
    var id: String { text }
}

struct Insights: Decodable {
    let patterns: [PatternRow]
    let needs: [NeedRow]
    let notes: [NoteRow]
    let graded: Int
}

/// Your two ratings, on the contest scale the problems are rated on.
struct Rating: Decodable {
    let you, spread, code, tries, aimAbove: Int
}

/// A pattern you have tried: its share of the pull, and what sets it.
struct PullRow: Decodable, Identifiable {
    let slug, name, why: String
    let share, weak, recent: Double
    let idea, code: Int
    var id: String { slug }
}

/// A pattern that has never been the main one of a problem you tried.
struct NewPatternRow: Decodable, Identifiable {
    let slug, name: String
    let share: Double
    var id: String { slug }
}

/// The share of new problems that leave the pull for new ground, where they go
/// ("a new pattern"), how many new patterns are left, and the rule in full.
struct NewGround: Decodable {
    let share: Double
    let goesTo: String
    let left: Int
    let rule: String
    let patterns: [NewPatternRow]
}

/// Where you stand, for the top of Today: the core's "standing" command.
struct Standing: Decodable {
    let rating: Rating
    let newGround: NewGround
    let pull: [PullRow]
    /// What sets a pattern's pull, in words, with the numbers the picker runs on.
    let pullRule: String
    /// New problems in today's queue you haven't graded, and how many new ones a day brings.
    let waiting, newADay: Int
}

struct AppSettings: Decodable {
    var codeCap, codeNew, codeReviews: Int
    var clock, company: String
    /// The section you are working in: "code" or "top150".
    var section: String
    var premium: Bool
    /// "2026-12-15", or empty for none.
    var interviewDate: String
    /// With a date: today's share of new problems that explore, and where it ends.
    var exploreToday: Double?
    var exploreEnd: Double?
}

struct SettingsReply: Decodable { let settings: AppSettings }
