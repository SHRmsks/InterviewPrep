#!/usr/bin/env python3
"""Keeps your practice record in git, so another Mac can pick it up.

  make save-progress    this Mac's record -> progress/, committed and pushed
  make load-progress    the newest record on GitHub -> this Mac

The record is the app's whole data folder except its backups: your grades and
settings (state.json), the code you pasted and the coach's judgements.

Two Macs can both have practised since they last synced. Neither copy may then
replace the other, because one side's grades would be lost. So each Mac keeps a
fingerprint of the record as of its last sync. Whichever copy still matches the
fingerprint hasn't changed and is safe to replace. If neither matches, nothing is
written, and you say which one to keep with REPLACE=1.
"""

import datetime
import hashlib
import json
import os
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SAVED = os.path.join(ROOT, "progress")
LIVE = os.environ.get("INTERVIEWPREP_DATA_DIR") or os.path.expanduser("~/Library/Application Support/InterviewPrep")
STATE = "state.json"
FINGERPRINT = "last-sync.txt"   # in the data folder, never in git: it's about this Mac


def is_record(name):
    """False for backups, half-written files and the fingerprint, which stay on one Mac."""
    base = os.path.basename(name)
    return not (base.startswith(".") or base.endswith((".bak", ".tmp")) or base == FINGERPRINT
                or base.startswith(("state.backup", "state.unreadable")))


def read_folder(folder):
    files = {}
    for parent, _, names in os.walk(folder):
        for name in names:
            path = os.path.join(parent, name)
            relative = os.path.relpath(path, folder)
            if is_record(relative):
                with open(path, "rb") as f:
                    files[relative] = f.read()
    return files


def compact(value):
    return json.dumps(value, separators=(",", ":"), ensure_ascii=False)


def one_per_line(state):
    """The same JSON with each grade on its own line, so a git diff shows what you did that day."""
    parts = []
    for key, value in state.items():
        if isinstance(value, list) and value:
            value = "[\n" + ",\n".join("  " + compact(item) for item in value) + "\n]"
        else:
            value = compact(value)
        parts.append(compact(key) + ": " + value)
    return "{\n" + ",\n".join(parts) + "\n}\n"


def fingerprint(files):
    """The queue is left out: the app rewrites it every new day, whether or not you practise."""
    total = hashlib.sha256()
    for name in sorted(files):
        content = files[name]
        if name == STATE:
            state = json.loads(content)
            state.pop("plan", None)
            content = json.dumps(state, sort_keys=True).encode()
        total.update(("%s %d\n" % (name, len(content))).encode() + content)
    return total.hexdigest()


def grades(files):
    return json.loads(files[STATE])["events"] if STATE in files else []


def is_empty(files):
    """True for a Mac that has never been used, even if the app was opened there once."""
    return not grades(files) and set(files) <= {STATE}


def summary(files):
    events = grades(files)
    code = sum(name.startswith("profile/attempts/") for name in files)
    last = max((e["d"] for e in events), default="never")
    return "%d grades, last on %s, %d code files" % (len(events), last, code)


def write_folder(folder, files, old):
    """Makes the folder's record match. The state goes last: the running app reloads when it changes."""
    for name in sorted(files, key=lambda n: n == STATE):
        if old.get(name) == files[name]:
            continue
        path = os.path.join(folder, name)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path + ".tmp", "wb") as f:
            f.write(files[name])
        os.replace(path + ".tmp", path)
    for name in set(old) - set(files):
        os.remove(os.path.join(folder, name))


def last_sync():
    path = os.path.join(LIVE, FINGERPRINT)
    if not os.path.exists(path):
        return None
    with open(path) as f:
        return f.read().strip()


def remember(mark):
    with open(os.path.join(LIVE, FINGERPRINT), "w") as f:
        f.write(mark + "\n")


def stop(message, live, saved):
    sys.exit("%s\n  This Mac:    %s\n  Saved copy:  %s\nNothing was changed." % (message, summary(live), summary(saved)))


def save(replace):
    live, saved = read_folder(LIVE), read_folder(SAVED)
    if is_empty(live):
        sys.exit("There is no progress on this Mac to save. Looked in %s" % LIVE)
    mark, saved_mark = fingerprint(live), fingerprint(saved)
    if mark == saved_mark:
        remember(mark)
        print("Already saved: %s." % summary(live))
        return
    if saved and saved_mark != last_sync() and not replace:
        if mark == last_sync():
            stop("The saved copy is newer than this Mac. Run: make load-progress", live, saved)
        stop("The saved copy has changes this Mac hasn't seen, and this Mac has changes of its own.\n"
             "To keep this Mac's:         make save-progress REPLACE=1   (the other stays in git history)\n"
             "To keep the saved copy's:   make load-progress REPLACE=1   (this Mac's is backed up first)", live, saved)

    files = dict(live)
    files[STATE] = one_per_line(json.loads(live[STATE])).encode()
    write_folder(SAVED, files, saved)
    git = ["git", "-C", ROOT]
    subprocess.run(git + ["add", "--", "progress"], check=True)
    # Only this folder, so work in progress on the app itself never rides along.
    subprocess.run(git + ["commit", "--quiet", "-m", "Progress: " + summary(live), "--", "progress"], check=True)
    remember(mark)
    print("Saved: %s." % summary(live))


def load(replace):
    live, saved = read_folder(LIVE), read_folder(SAVED)
    if not saved:
        sys.exit("There is no saved progress yet. On the Mac that has it, run: make save-progress")
    mark, live_mark = fingerprint(saved), fingerprint(live)
    if mark == live_mark:
        remember(mark)
        print("Already up to date: %s." % summary(live))
        return
    if not is_empty(live) and live_mark != last_sync():
        if not replace:
            if mark == last_sync():
                stop("This Mac is newer than the saved copy. Run: make save-progress", live, saved)
            stop("This Mac has progress the saved copy may not have.\n"
                 "To keep the saved copy's:   make load-progress REPLACE=1   (this Mac's is backed up first)\n"
                 "To keep this Mac's:         make save-progress REPLACE=1   (the other stays in git history)", live, saved)
        backup = "%s backup before load %s" % (LIVE, datetime.datetime.now().strftime("%Y-%m-%d %H%M%S"))
        shutil.copytree(LIVE, backup)
        print("This Mac's record was copied to %s" % backup)

    files = dict(saved)
    files[STATE] = compact(json.loads(saved[STATE])).encode()   # as the app writes it
    write_folder(LIVE, files, live)
    remember(mark)
    print("Loaded: %s." % summary(saved))


if __name__ == "__main__":
    commands = {"save": save, "load": load}
    if len(sys.argv) < 2 or sys.argv[1] not in commands or sys.argv[2:] not in ([], ["--replace"]):
        sys.exit("Use: make save-progress, or make load-progress")
    commands[sys.argv[1]](replace="--replace" in sys.argv)
