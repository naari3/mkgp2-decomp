"""Regression tests for operational progress and publication acceptance."""
import io
import os
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))  # sibling modules, also under python3 -I
from progress_metrics import is_nonmatching, source_metrics
from verify_publication import verify
from gen_progress_page import unit_row, timeline_points


class ProgressTests(unittest.TestCase):
    def test_module_prefix_and_source_path(self):
        self.assertTrue(is_nonmatching({"name": "main/game/A",
            "metadata": {"source_path": "src/game/A.cpp"}}, {"game/A.cpp"}))
        self.assertTrue(is_nonmatching({"name": "main/game/A"}, {"game/A"}))
        self.assertFalse(is_nonmatching({"name": "main/game/AB"}, {"game/A"}))
        row = unit_row({"name": "main/game/A", "metadata": {
            "source_path": "src/game/A.cpp"}}, {}, {"game/A.cpp"})
        self.assertIn(">nonmatching</span>", row)

    def test_linked_exact_native_only(self):
        def unit(name, complete, fns):
            return {"name": name, "metadata": {"complete": complete}, "functions": fns}
        def fn(name, size, pct=100):
            return {"name": name, "size": str(size), "fuzzy_match_percent": pct}
        report = {"measures": {"total_code": "1000"}, "units": [
            unit("main/game/A", True, [fn("native", 100), fn("asm", 40), fn("near", 20, 99)]),
            unit("main/game/B", False, [fn("source_only", 300)]),
            unit("main/game/C", True, [fn("nm", 200)])]}
        scan = {"asm_fns": {"asm": {}, "unlinked_asm": {}},
                "nonmatching_units": ["game/C"]}
        self.assertEqual(source_metrics(report, scan)["true_matched_code"], 100)
        self.assertEqual(source_metrics(report, scan)["true_matched_functions"], 1)

    def test_original_asm_is_apart_from_true_c_and_from_work(self):
        report = {"measures": {"total_code": "1000"}, "units": [
            {"name": "main/dolphin/os/OS", "metadata": {"complete": True}, "functions": [
                {"name": "c_fn", "size": "100", "fuzzy_match_percent": 100},
                {"name": "sdk_asm", "size": "40", "fuzzy_match_percent": 100},
                {"name": "game_asm", "size": "30", "fuzzy_match_percent": 100}]}]}
        scan = {"asm_fns": {"sdk_asm": {"original": True}, "game_asm": {"original": False}},
                "nonmatching_units": []}
        m = source_metrics(report, scan)
        self.assertEqual(m["true_matched_code"], 100)
        self.assertEqual(m["original_asm_code"], 40)
        self.assertEqual(m["source_matched_code"], 140)

    def test_scanner_marks_original_asm_by_unit_and_exception(self):
        import scan_asm_fns
        orig = {"unit_prefixes": ("dolphin/",), "functions": {"GameOriginal"}, "not_original": {"WasC"}}
        self.assertTrue(scan_asm_fns.is_original("PPCMfmsr", "dolphin/base/PPCArch.c", orig))
        self.assertFalse(scan_asm_fns.is_original("WasC", "dolphin/os/OS.c", orig))
        self.assertTrue(scan_asm_fns.is_original("GameOriginal", "game/A.c", orig))
        self.assertFalse(scan_asm_fns.is_original("CarObject_MainUpdate", "game/A.c", orig))

    def test_old_metric_series_is_not_joined_to_new_definition(self):
        row = {"sha": "a" * 40, "ts": "2026-10-23T00:00:00Z",
               "matched_code_percent": 10, "true_matched_code_percent": 2}
        points = timeline_points([row, dict(row, true_c_metric_version=2)])
        self.assertIsNone(points[0]["c"])
        self.assertEqual(points[1]["c"], 2)

    def test_history_sorts_mixed_offsets_by_instant(self):
        import json, tempfile
        from pathlib import Path
        from gen_progress_page import load_history_file
        from progress_history import write_history
        rows = [{"sha": "a", "ts": "2026-11-07T11:20:57Z"},
                {"sha": "b", "ts": "2026-11-07T11:21:13+09:00"},
                {"sha": "c", "ts": "2026-11-07T11:22:03Z"}]
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "h.jsonl"
            write_history(p, rows)
            order = [json.loads(l)["sha"] for l in p.read_text().splitlines()]
            self.assertEqual(order, ["b", "a", "c"])
            self.assertEqual([r["sha"] for r in load_history_file(p)],
                             ["b", "a", "c"])

    def test_empty_report_is_zero(self):
        self.assertEqual(source_metrics({}, {"asm_fns": {},
            "nonmatching_units": []})["true_matched_code"], 0)

    def test_history_uses_shared_linked_definition(self):
        from pathlib import Path
        from progress_history import entry_from_report
        scan = {"asm_fns": {}, "nonmatching_units": [],
                "asm_fn_count": 0, "asm_fn_code": 0}
        with patch.object(Path, "open", return_value=io.StringIO(
                '{"measures":{"matched_code":"99","total_code":"100"},"units":[]}')):
            with patch("scan_asm_fns.scan_repo", return_value=scan):
                entry = entry_from_report(Path("report"), "a" * 40, "now")
        self.assertEqual(entry["true_matched_code"], 0)
        self.assertEqual(entry["true_c_metric_version"], 2)


class PublicationTests(unittest.TestCase):
    sha = "a" * 40

    def check(self, conclusion="success", public=None, deploy="success"):
        runs = [{"headSha": self.sha, "databaseId": 1}]
        details = {"status": "completed", "conclusion": conclusion, "url": "run",
                   "jobs": [{"name": "build (GNLJ82)", "conclusion": "success"},
                            {"name": "deploy-pages", "conclusion": deploy}]}
        response = io.BytesIO(("commit <code>" + (public or self.sha) + "</code>").encode())
        response.status = 200
        with patch("verify_publication.gh_json", side_effect=[runs, details]), patch(
                "verify_publication.urllib.request.urlopen", return_value=response) as url:
            result = verify(self.sha, "repo", "https://example.org/")
            return result, url.called

    def test_success_requires_public_sha(self):
        self.assertTrue(self.check()[0]["ok"])
        self.assertFalse(self.check(public="b" * 40)[0]["ok"])

    def test_ci_or_deploy_failure_never_accepts(self):
        self.assertEqual(self.check(conclusion="failure")[1], False)
        self.assertEqual(self.check(deploy="skipped")[1], False)

    def test_pending_run_not_success(self):
        with patch("verify_publication.gh_json", return_value=[]):
            self.assertEqual(verify(self.sha, "repo", "page")["reason"], "ci_not_started")

    def test_short_sha_rejected(self):
        with self.assertRaises(ValueError):
            verify("abc123", "repo", "page")


class RestorationPageTests(unittest.TestCase):
    def test_page_renders_from_partial_numbers(self):
        import gen_restoration_page as G
        d = {"classes": {"error": "no rtti"}, "offsets": {"accesses": 5, "through_macros": 3,
             "written_out": 2, "files": 1, "top_files": [["src/game/A.c", 5]]}}
        hist = [{"sha": "a" * 40, "ts": "2026-01-01T10:00:00+09:00", "offset_accesses": 9},
                {"sha": "b" * 40, "ts": "2026-01-01T23:00:00+00:00", "offset_accesses": 7},
                {"sha": "c" * 40, "ts": "2026-03-01T00:00:00+00:00", "offset_accesses": 6},
                {"sha": "d" * 40, "ts": "2026-03-02T00:00:00+00:00", "offset_accesses": 5}]
        days = G.daily(hist)
        self.assertEqual([x["sha"][0] for x in days], ["b", "c", "d"])
        page = G.render(d, hist, commit="d" * 40)
        self.assertIn("Byte-offset accesses left", page)
        self.assertIn('[["2026-03-01", 6], ["2026-03-02", 5]]', page)   # starts after the 30-day pause
        self.assertNotIn("{tiles}", page)


if __name__ == "__main__":
    unittest.main()
