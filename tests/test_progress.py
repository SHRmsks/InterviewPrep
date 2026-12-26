#!/usr/bin/env python3
"""scripts/progress.py, run as two Macs that share one repository.

Run with: make test

Both Macs are scratch folders, so your own record is never read or written.
"""

import json
import os
import shutil
import subprocess
import sys
import tempfile

failures = 0


def check(what, passed):
    global failures
    failures += not passed
    if not passed:
        print("FAILED: " + what)


def write(folder, name, text):
    path = os.path.join(folder, name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8") as f:
        f.write(text)


def read(folder, name):
    with open(os.path.join(folder, name), encoding="utf-8") as f:
        return f.read()


def state(*graded, plan="2026-11-20"):
    events = [{"id": name, "g": "b", "d": "2026-11-20"} for name in graded]
    return json.dumps({"v": 3, "settings": {"company": "é"}, "events": events, "hidden": [],
                       "plan": {"code": {"date": plan}}}, separators=(",", ":"), ensure_ascii=False)


with tempfile.TemporaryDirectory() as root:
    repo, a, b = (os.path.join(root, name) for name in ("repo", "a", "b"))
    os.makedirs(os.path.join(repo, "scripts"))
    shutil.copy("scripts/progress.py", os.path.join(repo, "scripts"))
    for command in (["init", "-q"], ["config", "user.name", "test"], ["config", "user.email", "test@localhost"],
                    ["config", "commit.gpgsign", "false"]):
        subprocess.run(["git", "-C", repo] + command, check=True)

    def run(mac, *args):
        return subprocess.run([sys.executable, "-I", os.path.join(repo, "scripts/progress.py"), *args],
                              env=dict(os.environ, INTERVIEWPREP_DATA_DIR=mac), capture_output=True, text=True)

    def commits():
        done = subprocess.run(["git", "-C", repo, "rev-list", "--count", "--all"], capture_output=True, text=True)
        return int(done.stdout)

    def works(mac, *args):
        return run(mac, *args).returncode == 0

    write(a, "state.json", state("lc1"))
    write(a, "state.backup.json", "old")
    write(a, "profile/profile.md.bak", "old")
    write(a, "profile/attempts/lc1/2026-11-20.cpp", "int x;")
    write(repo, "unrelated.txt", "staged, not finished")
    subprocess.run(["git", "-C", repo, "add", "unrelated.txt"], check=True)

    check("loading before anything was saved is refused", not works(b, "load"))
    check("an empty Mac has nothing to save", not works(b, "save"))
    check("the first save works", works(a, "save") and commits() == 1)
    kept = subprocess.run(["git", "-C", repo, "ls-files", "progress"], capture_output=True, text=True).stdout.split()
    check("backups stay out of git", kept == ["progress/profile/attempts/lc1/2026-11-20.cpp", "progress/state.json"])
    committed = subprocess.run(["git", "-C", repo, "ls-tree", "-r", "--name-only", "HEAD"], capture_output=True, text=True)
    check("other staged work is not committed", "unrelated.txt" not in committed.stdout)

    write(b, "state.json", state(plan="2026-11-21"))   # the app was opened once
    check("a new Mac loads", works(b, "load"))
    check("the state arrives byte for byte", read(b, "state.json") == read(a, "state.json"))
    check("the code arrives", read(b, "profile/attempts/lc1/2026-11-20.cpp") == "int x;")

    write(a, "state.json", state("lc1", plan="2026-11-22"))
    check("a new day's queue alone is not saved", works(a, "save") and commits() == 1)

    write(b, "state.json", state("lc1", "lc2"))
    check("practice on one Mac is saved from it", works(b, "save") and commits() == 2)
    check("saving over it from the older Mac is refused", not works(a, "save") and commits() == 2)
    check("the older Mac loads it", works(a, "load") and read(a, "state.json") == state("lc1", "lc2"))

    write(a, "state.json", state("lc1"))   # an undone grade
    check("an undone grade can be saved", works(a, "save") and works(b, "load") and read(b, "state.json") == state("lc1"))

    write(a, "state.json", state("lc1", "lc3"))
    write(b, "state.json", state("lc1", "lc4"))
    check("one of two changed Macs saves", works(a, "save"))
    refused = run(b, "load")
    check("the other is not loaded over", refused.returncode != 0 and "REPLACE=1" in refused.stderr
          and read(b, "state.json") == state("lc1", "lc4"))
    check("nor may it save over the first", not works(b, "save"))
    check("replacing loads", works(b, "load", "--replace") and read(b, "state.json") == state("lc1", "lc3"))
    backups = [name for name in os.listdir(root) if name.startswith("b backup before load")]
    check("and keeps a backup", len(backups) == 1
          and read(os.path.join(root, backups[0]), "state.json") == state("lc1", "lc4"))

print("progress sync: %s" % ("%d failed" % failures if failures else "all passed"))
sys.exit(failures > 0)
