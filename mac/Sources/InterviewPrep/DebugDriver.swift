#if DEBUG
import AppKit
import Foundation
import SwiftUI

/// A debug-build test driver. With INTERVIEWPREP_SNAPSHOT_DIR set, it walks the real
/// app through its main flows and saves a PNG of each screen, so the UI can be
/// checked without Screen Recording permission. Not compiled into release builds.
@MainActor
enum DebugDriver {
    static func runIfRequested(model: AppModel) {
        let environment = ProcessInfo.processInfo.environment
        guard let directory = environment["INTERVIEWPREP_SNAPSHOT_DIR"] else { return }
        if environment["INTERVIEWPREP_DARK"] != nil { NSApp.appearance = NSAppearance(named: .darkAqua) }

        Task { @MainActor in
            var log: [String] = []
            @MainActor func shot(_ name: String, of window: NSWindow? = nil) async {
                try? await Task.sleep(for: .milliseconds(700))
                save(name, to: directory, window: window)
                log.append(name)
            }

            // A taller window than the screen is fine here: the picture is drawn from the view, not the display.
            if let height = environment["INTERVIEWPREP_SNAPSHOT_HEIGHT"].flatMap(Double.init),
               let window = NSApp.windows.first(where: { $0.isVisible }) {
                window.setContentSize(NSSize(width: window.contentLayoutRect.width, height: height))
            }
            // Changes made outside the app: Today is saved, then again after each reload
            // that follows one, with nothing clicked. The test writes to the data folder
            // between pictures, as the coach and the command-line tool do.
            if let count = environment["INTERVIEWPREP_SNAPSHOT_WATCH"].flatMap(Int.init) {
                await shot("w0-before")
                for step in 1...max(1, count) {
                    let seen = model.dataVersion
                    var tenths = 0
                    while model.dataVersion == seen && tenths < 300 {
                        try? await Task.sleep(for: .milliseconds(100))
                        tenths += 1
                    }
                    log.append("w\(step): " + (model.dataVersion == seen ? "no reload in 30 seconds" : "reloaded"))
                    await shot("w\(step)-after")
                }
                try? log.joined(separator: "\n").write(
                    toFile: directory + "/done.txt", atomically: true, encoding: .utf8)
                NSApp.terminate(nil)
                return
            }
            await shot("01-today")
            // The panel under the progress bars, opened to every pattern, then back as it was.
            let defaults = UserDefaults.standard
            let showedEveryPattern = defaults.bool(forKey: TodayView.showsEveryPatternKey)
            defaults.set(!showedEveryPattern, forKey: TodayView.showsEveryPatternKey)
            await shot(showedEveryPattern ? "01b-today-patterns-hidden" : "01b-today-every-pattern")
            defaults.set(showedEveryPattern, forKey: TodayView.showsEveryPatternKey)
            // A quick look at Today alone: nothing is clicked or graded, and the app never comes to the front.
            if environment["INTERVIEWPREP_SNAPSHOT_TODAY_ONLY"] != nil {
                try? log.joined(separator: "\n").write(
                    toFile: directory + "/done.txt", atomically: true, encoding: .utf8)
                NSApp.terminate(nil)
                return
            }
            // Claude Code's sign-in alone: the Coach line and Settings at each step. "cancel"
            // stops the sign-in halfway and "quit" quits during it, which has to stop Claude Code
            // too. Nothing is graded, and the app never comes to the front.
            if let ending = environment["INTERVIEWPREP_SNAPSHOT_SIGN_IN"] {
                var opened: [String] = []
                model.openLink = { url in
                    opened.append(url.absoluteString)
                    return environment["INTERVIEWPREP_LINK_FAILS"] == nil
                }
                @MainActor func step(_ name: String) async {
                    await shot(name)
                    await shot(name + "-settings", of: settingsWindow(model))
                    log.append("  sign-in \(model.claudeSignIn), in Claude \(model.reviewInClaude), "
                        + "opened \(opened), error \(model.errorText ?? "none")")
                    model.errorText = nil
                }
                await step("s1-at-launch")
                model.startReview()
                while model.reviewRunning { try? await Task.sleep(for: .milliseconds(100)) }
                await step("s2-after-review")
                model.reviewText = nil
                model.reviewInClaudeApp()
                await step("s3-claude-app")
                model.signInToClaude()
                model.signInToClaude()   // a double press starts one sign-in
                await step("s4-signing-in")
                if ending == "cancel" { model.cancelClaudeSignIn() }
                if ending != "quit" {
                    for _ in 0..<600 where model.claudeSignIn == .waiting { try? await Task.sleep(for: .milliseconds(100)) }
                    await step("s5-after-sign-in")
                }
                try? log.joined(separator: "\n").write(
                    toFile: directory + "/done.txt", atomically: true, encoding: .utf8)
                NSApp.terminate(nil)
                return
            }
            let (settings, outcome) = await clickSettingsButton()
            log.append("settings button: \(outcome)")
            if let settings {
                await shot("01a-settings", of: settings)
                settings.close()
            }
            model.section = .library
            await shot("03-library")
            model.section = .insights
            await shot("04-insights")
            model.section = .today

            // The other section, and back: each queue is as it was left.
            let chosen = model.today?.section ?? SectionName.top150
            model.choose(section: chosen == SectionName.top150 ? SectionName.code : SectionName.top150)
            await shot("04a-other-section")
            model.choose(section: chosen)
            await shot("04b-section-back")

            model.start()
            await shot("05-problem-front")

            let clipboard = NSPasteboard(name: .init("com.interviewprep.debug"))
            model.clipboard = clipboard
            clipboard.clearContents()
            clipboard.setString("int first() {\n  return 1;\n}\n", forType: .string)
            model.pasteAttempt()
            model.pasteAttempt()  // a double press saves once
            await shot("05a-attempt-saved")
            clipboard.clearContents()
            clipboard.setString("int second();\n", forType: .string)
            log.append("key window for shortcut: \(await pressCommandV())")
            await shot("05b-attempt-by-shortcut")

            model.reveal()
            await shot("06-problem-back")
            model.pick(grade: "r")
            await shot("09-after-commit")
            model.undoLast()
            await shot("13-after-undo")
            model.reveal()
            model.pick(grade: "r")   // graded again, so the screens after this show a day with a grade in it
            model.exitSession()

            model.startMock()
            await shot("16-mock")
            model.exitSession()
            await shot("17-today-after")

            model.section = .insights
            await shot("18-insights-after")

            model.section = .today
            await shot("19-review-bar")
            if environment["INTERVIEWPREP_TRY_REVIEW"] != nil {
                model.startReview()
                await shot("20-review-running")
                while model.reviewRunning { try? await Task.sleep(for: .seconds(1)) }
                await shot("21-review-done")
                log.append("review error: \(model.errorText ?? "none")")
                log.append("sign-in: \(model.claudeSignIn)")
                model.errorText = nil
                model.reviewText = nil
                await shot("22-back-on-today")
            }

            try? log.joined(separator: "\n").write(
                toFile: directory + "/done.txt", atomically: true, encoding: .utf8)
            NSApp.terminate(nil)
        }
    }

    /// Settings drawn in a window that is never put on screen, so a look at it
    /// needs no click and takes nobody's focus.
    private static func settingsWindow(_ model: AppModel) -> NSWindow {
        let window = NSWindow(contentViewController: NSHostingController(rootView: SettingsView().environment(model)))
        window.isReleasedWhenClosed = false
        return window
    }

    /// ⌘V through the app's normal event path, as the keyboard would send it.
    /// Returns whether the window was key when it went.
    private static func pressCommandV() async -> Bool {
        guard let window = await keyWindow() else { return false }
        for type in [NSEvent.EventType.keyDown, .keyUp] {
            guard let event = NSEvent.keyEvent(
                with: type, location: .zero, modifierFlags: .command,
                timestamp: ProcessInfo.processInfo.systemUptime, windowNumber: window.windowNumber,
                context: nil, characters: "v", charactersIgnoringModifiers: "v",
                isARepeat: false, keyCode: 9) else { continue }
            NSApp.sendEvent(event)
        }
        return window.isKeyWindow
    }

    /// Clicks the sidebar's Settings button with a real mouse event, so the test
    /// goes through the button itself. It can't be looked up by name from in here,
    /// because SwiftUI builds its accessibility tree only for an assistive app.
    /// Returns the window that opened, and what happened, for the log.
    private static func clickSettingsButton() async -> (NSWindow?, String) {
        guard let window = await keyWindow() else { return (nil, "no window to click in") }
        guard let sidebar = splitView(in: window.contentView)?.arrangedSubviews.first else {
            return (nil, "no sidebar found")
        }
        // The button fills the bottom of the sidebar, about 36 points tall.
        let frame = sidebar.convert(sidebar.bounds, to: nil)
        let before = Set(NSApp.windows.filter(\.isVisible).map { ObjectIdentifier($0) })
        for type in [NSEvent.EventType.leftMouseDown, .leftMouseUp] {
            guard let event = NSEvent.mouseEvent(
                with: type, location: NSPoint(x: frame.midX, y: frame.minY + 18), modifierFlags: [],
                timestamp: ProcessInfo.processInfo.systemUptime, windowNumber: window.windowNumber,
                context: nil, eventNumber: 0, clickCount: 1, pressure: 1) else { continue }
            NSApp.sendEvent(event)
        }
        for _ in 0..<40 {
            try? await Task.sleep(for: .milliseconds(50))
            if let opened = NSApp.windows.first(where: { $0.isVisible && !before.contains(ObjectIdentifier($0)) }) {
                return (opened, "opened \"\(opened.title)\"")
            }
        }
        return (nil, "clicked, but no window opened within 2 seconds")
    }

    /// Activation lands on a later turn of the run loop, and an event sent before
    /// then reaches no window, so this waits up to 2 seconds for the window to be key.
    private static func keyWindow() async -> NSWindow? {
        NSApp.setActivationPolicy(.regular)
        NSApp.activate(ignoringOtherApps: true)
        guard let window = NSApp.windows.first(where: \.isVisible) else { return nil }
        window.makeKeyAndOrderFront(nil)
        for _ in 0..<40 where !window.isKeyWindow {
            try? await Task.sleep(for: .milliseconds(50))
        }
        return window
    }

    private static func splitView(in view: NSView?) -> NSSplitView? {
        guard let view else { return nil }
        if let split = view as? NSSplitView { return split }
        for child in view.subviews {
            if let found = splitView(in: child) { return found }
        }
        return nil
    }

    private static func save(_ name: String, to directory: String, window chosen: NSWindow? = nil) {
        let window = chosen
            ?? NSApp.windows.first { $0.isVisible && $0.isSheet }
            ?? NSApp.windows.first { $0.isVisible && $0.contentView != nil }
        guard let view = window?.contentView,
              let rep = view.bitmapImageRepForCachingDisplay(in: view.bounds) else { return }
        view.cacheDisplay(in: view.bounds, to: rep)
        guard let png = rep.representation(using: .png, properties: [:]) else { return }
        try? png.write(to: URL(fileURLWithPath: "\(directory)/\(name).png"))
    }
}
#endif
