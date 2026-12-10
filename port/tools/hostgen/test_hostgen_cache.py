# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 the OpenRAC contributors
"""hostgen_cache.py, the store of outputs that build trees share, on synthetic output folders:

    python3 -m unittest discover -s port/tools/hostgen -p test_hostgen_cache.py

What a restore must do: write what the entry holds, leave a file whose bytes are already there
alone (its time stays, so the build compiles only what changed), remove what the entry does not
hold, and refuse an entry that is not whole.
"""
import json
import os
import tempfile
import unittest
from pathlib import Path
from unittest import mock

import hostgen
import hostgen_cache


def write(root: Path, files: dict[str, str]) -> None:
    for name, text in files.items():
        path = root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)


def read(root: Path) -> dict[str, str]:
    return {name: (root / name).read_text() for name in hostgen_cache.files_of(root)}


class StoreTest(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.cache = self.root / "cache"
        self.out = self.root / "out"
        self.files = {"a.c": "int a;\n", "core/b.c": "int b;\n", "prep/include/h.h": "#define H 1\n", "units.txt": "a.c\n"}
        write(self.out, self.files)
        # What a tree keeps for itself, and what is being written, is not an output.
        write(self.out, {"inputs.cache": "x", "inputs.sha256": "y", "core/c.c.tmp": "t", "prep/.openrac-header.lock/owner": "l"})

    def test_files_of_names_the_outputs_only(self):
        self.assertEqual(hostgen_cache.files_of(self.out), sorted(self.files))

    def test_store_then_restore_into_a_fresh_folder(self):
        key = hostgen_cache.key("portable")
        self.assertTrue(hostgen_cache.store(self.cache, "g", key, self.out))
        fresh = self.root / "fresh"
        done = hostgen_cache.restore(hostgen_cache.entry_dir(self.cache, "g", key), fresh)
        self.assertEqual(done, {"copied": 4, "kept": 0, "removed": 0})
        self.assertEqual(read(fresh), self.files)
        self.assertFalse((fresh / "inputs.sha256").exists())  # the stamp is the caller's, written last

    def test_a_second_store_of_the_same_key_changes_nothing(self):
        key = hostgen_cache.key("portable")
        self.assertTrue(hostgen_cache.store(self.cache, "g", key, self.out))
        write(self.out, {"a.c": "int changed;\n"})
        self.assertFalse(hostgen_cache.store(self.cache, "g", key, self.out))
        fresh = self.root / "fresh"
        hostgen_cache.restore(hostgen_cache.entry_dir(self.cache, "g", key), fresh)
        self.assertEqual((fresh / "a.c").read_text(), "int a;\n")

    def test_restore_leaves_equal_files_alone_and_fixes_the_rest(self):
        key = hostgen_cache.key("portable")
        hostgen_cache.store(self.cache, "g", key, self.out)
        tree = self.root / "tree"
        write(tree, {**self.files, "a.c": "int old;\n", "stale.c": "gone\n", "inputs.cache": "mine"})
        old_time = 1_000_000_000
        os.utime(tree / "core/b.c", (old_time, old_time))
        done = hostgen_cache.restore(hostgen_cache.entry_dir(self.cache, "g", key), tree)
        self.assertEqual(done, {"copied": 1, "kept": 3, "removed": 1})
        self.assertEqual(read(tree), self.files)
        self.assertEqual(int((tree / "core/b.c").stat().st_mtime), old_time)  # untouched: no recompile of it
        self.assertEqual((tree / "inputs.cache").read_text(), "mine")  # the tree's own state stays

    def test_an_entry_that_is_not_whole_is_refused_before_anything_changes(self):
        key = hostgen_cache.key("portable")
        hostgen_cache.store(self.cache, "g", key, self.out)
        entry = hostgen_cache.entry_dir(self.cache, "g", key)
        (entry / "out" / "core/b.c").unlink()
        tree = self.root / "tree"
        write(tree, {"a.c": "int old;\n"})
        self.assertIsNone(hostgen_cache.restore(entry, tree))
        self.assertEqual((tree / "a.c").read_text(), "int old;\n")
        self.assertIsNone(hostgen_cache.restore(self.cache / "g" / "nothing", tree))
        manifest = json.loads((entry / "manifest.json").read_text())
        manifest["format"] = 0
        (entry / "manifest.json").write_text(json.dumps(manifest))
        self.assertIsNone(hostgen_cache.restore(entry, tree))

    def test_only_the_most_recently_used_entries_are_kept(self):
        with mock.patch.dict(os.environ, {hostgen_cache.KEEP_ENV: "2"}):
            for n in range(3):
                write(self.out, {"a.c": f"int a{n};\n"})
                hostgen_cache.store(self.cache, "g", hostgen_cache.key(f"p{n}"), self.out)
                entry = hostgen_cache.entry_dir(self.cache, "g", hostgen_cache.key(f"p{n}"))
                os.utime(entry / "manifest.json", (1_000 + n, 1_000 + n))
                hostgen_cache.prune(self.cache / "g")
        left = sorted(p.name for p in (self.cache / "g").iterdir())
        self.assertEqual(left, sorted([hostgen_cache.key("p1"), hostgen_cache.key("p2")]))

    def test_the_key_follows_the_inputs_and_the_switches_that_change_the_output(self):
        base = hostgen_cache.key("same")
        self.assertEqual(base, hostgen_cache.key("same"))
        self.assertNotEqual(base, hostgen_cache.key("other"))
        with mock.patch.dict(os.environ, {"OPENRAC_HOSTGEN_NO_DISC": "1"}):
            self.assertNotEqual(base, hostgen_cache.key("same"))

    def test_it_is_off_unless_the_variable_is_set(self):
        with mock.patch.dict(os.environ, {}, clear=False):
            os.environ.pop(hostgen_cache.ENV, None)
            self.assertIsNone(hostgen_cache.directory())
        with mock.patch.dict(os.environ, {hostgen_cache.ENV: str(self.cache)}):
            self.assertEqual(hostgen_cache.directory(), self.cache)


class PortableDigestTest(unittest.TestCase):
    def test_retail_files_count_by_name_and_content_not_by_path_or_time(self):
        with tempfile.TemporaryDirectory() as one, tempfile.TemporaryDirectory() as two:
            digests = []
            for base, mtime in ((Path(one) / "tree1" / "baserom", 1_000_000_000), (Path(two) / "other" / "place" / "baserom", 1_500_000_000)):
                write(base, {"SCUS.elf": "elf bytes", "levels_dump/level_00": "dump"})
                for f in base.rglob("*"):
                    os.utime(f, (mtime, mtime))
                h = hostgen.hashlib.sha256()
                hostgen._portable_files([base], h)
                digests.append(h.hexdigest())
            self.assertEqual(digests[0], digests[1])
            write(Path(one) / "tree1" / "baserom", {"SCUS.elf": "other bytes"})
            h = hostgen.hashlib.sha256()
            hostgen._portable_files([Path(one) / "tree1" / "baserom"], h)
            self.assertNotEqual(h.hexdigest(), digests[0])


if __name__ == "__main__":
    unittest.main()
