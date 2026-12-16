import Foundation

/// Another program, run to its end off the main thread. Everything the app starts
/// goes through here: a review, and Claude Code's sign-in.
enum Program {
    struct Output {
        let out: Data
        let err: Data
        let status: Int32

        var errorMessage: String {
            String(decoding: err, as: UTF8.self).trimmingCharacters(in: .whitespacesAndNewlines)
        }
    }

    /// The time limit stops the program, and so does cancelling the task this runs
    /// in. Either way it returns what the program had written by then.
    static func run(_ executable: URL, _ arguments: [String], in folder: URL? = nil,
                    timeLimit: TimeInterval) async throws -> Output {
        let process = Process()
        process.executableURL = executable
        process.arguments = arguments
        if let folder { process.currentDirectoryURL = folder }
        process.standardInput = FileHandle.nullDevice
        let outPipe = Pipe(), errPipe = Pipe()
        process.standardOutput = outPipe
        process.standardError = errPipe
        try process.run()

        let watchdog = DispatchWorkItem { if process.isRunning { process.terminate() } }
        DispatchQueue.global().asyncAfter(deadline: .now() + timeLimit, execute: watchdog)
        defer { watchdog.cancel() }
        return await withTaskCancellationHandler {
            // Both at once: a program blocks when either pipe is full.
            async let out = readToEnd(outPipe)
            async let err = readToEnd(errPipe)
            let (outBytes, errBytes) = await (out, err)
            process.waitUntilExit()
            return Output(out: outBytes, err: errBytes, status: process.terminationStatus)
        } onCancel: {
            process.terminate()
        }
    }

    /// On a queue of its own, because a sign-in can keep a pipe open for minutes and
    /// Swift's shared threads are few.
    private static func readToEnd(_ pipe: Pipe) async -> Data {
        await withCheckedContinuation { done in
            DispatchQueue.global().async {
                done.resume(returning: pipe.fileHandleForReading.readDataToEndOfFile())
            }
        }
    }
}
