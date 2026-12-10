# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 the OpenRAC contributors
"""A store of hostgen's outputs that build trees share (off unless OPENRAC_HOSTGEN_CACHE is set).

A translation of Deadlocked takes five to eight minutes, and every new build folder (a fresh
worktree, a wiped build directory, a branch switched back) started it again from nothing, although
the same inputs had been translated before. With OPENRAC_HOSTGEN_CACHE=DIR, hostgen.main

  * after a translation succeeds, copies the files it wrote to DIR/<game id>/<key>/out, and
  * before one, restores them from there when an entry for this key exists.

The key is the portable fingerprint of hostgen.inputs_digest: everything the digest hashes, the
retail data by content instead of by path and time, so two trees with the same inputs give the same
key wherever they are. The files are written like any other (a file whose bytes are already there is
left alone, so its time stays and the build compiles only what changed; a file that is not in the
entry goes), and the tree's own stamp (inputs.sha256) is written last: a restore ends where a
translation ends. Nothing here changes what a translation writes.

OPENRAC_HOSTGEN_CACHE_KEEP: how many entries per game are kept (default 4, the least recently used
go). A translation that writes outside --out (--program-out, --asm-interface-out, --asm-console)
is never stored or restored.
"""
from __future__ import annotations

import hashlib
import json
import os
import shutil
import sys
import time
from pathlib import Path

ENV = "OPENRAC_HOSTGEN_CACHE"
KEEP_ENV = "OPENRAC_HOSTGEN_CACHE_KEEP"
FORMAT = 1
# What a tree keeps for itself (not outputs): the stamp, the file-hash cache, and files being written.
TREE_STATE = ("inputs.cache", "inputs.sha256")


def directory() -> Path | None:
    """The shared store, or None when OPENRAC_HOSTGEN_CACHE is not set."""
    value = os.environ.get(ENV, "").strip()
    return Path(value) if value else None


def key(portable_digest: str) -> str:
    """The entry's name: the inputs, plus what else decides what hostgen writes (not the build's
    jobs or the path of the tree)."""
    h = hashlib.sha256()
    h.update(f"{FORMAT}\0{portable_digest}\0".encode())
    for name in ("OPENRAC_HOSTGEN_NO_DISC", "OPENRAC_CLANG"):
        h.update(f"{name}={os.environ.get(name, '')}\0".encode())
    h.update(f"{sys.version_info.major}.{sys.version_info.minor}".encode())
    return h.hexdigest()[:40]


def entry_dir(root: Path, game: str, k: str) -> Path:
    return root / game / k


def files_of(out: Path) -> list[str]:
    """Every file below OUT that is an output (POSIX names, sorted): not the tree's own state, not a
    file in the middle of being written, not a lock."""
    found: list[str] = []
    stack = [(str(out), "")]
    while stack:
        path, prefix = stack.pop()
        try:
            with os.scandir(path) as it:
                for e in it:
                    name = prefix + e.name
                    if e.is_dir(follow_symlinks=False):
                        if not e.name.startswith(".openrac-"):
                            stack.append((e.path, name + "/"))
                    elif e.is_file(follow_symlinks=False):
                        if name in TREE_STATE or e.name.endswith(".tmp") or e.name.endswith(".restore"):
                            continue
                        found.append(name)
        except OSError:
            continue
    return sorted(found)


def _same(a: Path, b: Path, size: int) -> bool:
    try:
        if b.stat().st_size != size:
            return False
        with open(a, "rb") as fa, open(b, "rb") as fb:
            while True:
                ca, cb = fa.read(1 << 20), fb.read(1 << 20)
                if ca != cb:
                    return False
                if not ca:
                    return True
    except OSError:
        return False


def restore(entry: Path, out: Path) -> dict | None:
    """Makes OUT hold what ENTRY holds. None when ENTRY is not a whole entry (nothing was changed
    then). Returns the counts of files copied, left alone and removed."""
    try:
        manifest = json.loads((entry / "manifest.json").read_text(encoding="utf-8"))
        if manifest.get("format") != FORMAT:
            return None
        files = manifest["files"]
        src = entry / "out"
        for rel, size in files:  # whole before anything is touched
            if not (src / rel).is_file() or (src / rel).stat().st_size != size:
                return None
    except (OSError, ValueError, KeyError, TypeError):
        return None
    out.mkdir(parents=True, exist_ok=True)
    copied = kept = 0
    for rel, size in files:
        d = out / rel
        if d.is_file() and _same(src / rel, d, size):
            kept += 1
            continue
        d.parent.mkdir(parents=True, exist_ok=True)
        tmp = d.with_name(d.name + ".restore")
        shutil.copyfile(src / rel, tmp)
        os.replace(tmp, d)  # a new time: what compiled the old bytes is out of date
        copied += 1
    wanted = {rel for rel, _ in files}
    removed = 0
    for rel in files_of(out):
        if rel not in wanted:
            try:
                (out / rel).unlink()
                removed += 1
            except OSError:
                pass
    try:
        os.utime(entry / "manifest.json")  # used now: the last to be pruned
    except OSError:
        pass
    return {"copied": copied, "kept": kept, "removed": removed}


def store(root: Path, game: str, k: str, out: Path) -> bool:
    """Copies OUT's outputs to the store as entry K, whole or not at all. False when K is there."""
    final = entry_dir(root, game, k)
    if final.exists():
        return False
    parent = final.parent
    parent.mkdir(parents=True, exist_ok=True)
    tmp = parent / f".tmp-{k[:12]}-{os.getpid()}"
    shutil.rmtree(tmp, ignore_errors=True)
    files = files_of(out)
    listing = []
    try:
        for rel in files:
            d = tmp / "out" / rel
            d.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(out / rel, d)
            listing.append([rel, d.stat().st_size])
        (tmp / "manifest.json").write_text(
            json.dumps({"format": FORMAT, "key": k, "game": game, "stored": time.time(), "files": listing}),
            encoding="utf-8")
        try:
            os.rename(tmp, final)
        except OSError:
            if not final.exists():  # not another run's entry: a real failure
                raise
            shutil.rmtree(tmp, ignore_errors=True)
            return False
    except BaseException:
        shutil.rmtree(tmp, ignore_errors=True)
        raise
    prune(parent)
    return True


def prune(parent: Path) -> None:
    """Keeps the most recently used entries of one game; clears what an interrupted store left."""
    try:
        keep = max(1, int(os.environ.get(KEEP_ENV, "4")))
    except ValueError:
        keep = 4
    entries = []
    now = time.time()
    for p in parent.iterdir():
        if p.name.startswith(".tmp-"):
            try:
                if now - p.stat().st_mtime > 3600:
                    shutil.rmtree(p, ignore_errors=True)
            except OSError:
                pass
        elif (p / "manifest.json").is_file():
            entries.append((p.joinpath("manifest.json").stat().st_mtime, p))
    for _, p in sorted(entries, reverse=True)[keep:]:
        shutil.rmtree(p, ignore_errors=True)
