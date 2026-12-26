#!/usr/bin/env python3
"""Test tools/native/wdc_names.py: the file is good, and the check finds each error. It needs no disc."""
import copy
import os
import sys
import unittest

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools", "native"))
import wdc_names as wn  # noqa: E402


class WdcNames(unittest.TestCase):
    def setUp(self):
        self.data = copy.deepcopy(wn.load(wn.FILE))
        self.names = self.data["names"]
        # Invented JP names: one for each different US name
        self.jp = [name.casefold() for name in self.names.values()]

    def test_file_is_good(self):
        self.assertEqual(wn.check_file(self.data), [])
        self.assertEqual(wn.check_discs(self.data, wn.KEYS, self.jp), [])

    def test_bad_names(self):
        for name in ("", "ElevenChars", "Two Words", "Ōra", 5):
            self.names["WDC431"] = name
            self.assertEqual(len(wn.check_file(self.data)), 1, name)

    def test_missing_name(self):
        del self.names["WDC862"]
        self.assertEqual(len(wn.check_file(self.data)), 1)

    def test_wrong_format(self):
        self.data["format_version"] = 2
        self.assertEqual(len(wn.check_file(self.data)), 1)

    def test_one_us_name_for_two_jp_names(self):
        self.jp[1] = "other"
        self.names["WDC432"] = self.names["WDC431"].upper()
        self.assertEqual(len(wn.check_discs(self.data, wn.KEYS, self.jp)), 1)

    def test_two_us_names_for_one_jp_name(self):
        self.jp[1] = self.jp[0]
        self.assertEqual(len(wn.check_discs(self.data, wn.KEYS, self.jp)), 1)

    def test_wrong_us_row(self):
        self.assertEqual(len(wn.check_discs(self.data, ["RIBBIT"] + wn.KEYS[1:], self.jp)), 1)


if __name__ == "__main__":
    unittest.main()
