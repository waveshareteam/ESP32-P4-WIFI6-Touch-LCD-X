#!/usr/bin/env python3
"""Unit tests for source-built ESP-IDF CI artifact packaging."""

from __future__ import annotations

import json
import shutil
import sys
import tempfile
import unittest
import zipfile
from pathlib import Path
from unittest import mock


sys.path.insert(0, str(Path(__file__).resolve().parent))
import build_esp_idf_artifact as artifact  # noqa: E402


VARIANT = {
    "slug": "lcd-7",
    "product": "ESP32-P4-WIFI6-Touch-LCD-7",
    "label": "7-inch ILI9881C",
    "amend": "lcd_7_dsi_touch_a",
    "resolution": "720x1280",
    "panel": "ILI9881C",
}


class ArtifactTests(unittest.TestCase):
    def fixture(self) -> tuple[Path, Path]:
        root = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, root, ignore_errors=True)
        project = root / "examples" / "esp-idf" / "demo"
        (project / "build" / "bootloader").mkdir(parents=True)
        (project / "sdkconfig.defaults").write_text("CONFIG_DEFAULT=y\n", encoding="utf-8")
        (project / "sdkconfig.ci").write_text("CONFIG_CI=y\n", encoding="utf-8")
        (project / "build" / "bootloader" / "bootloader.bin").write_bytes(b"boot")
        (project / "build" / "demo.bin").write_bytes(b"app")
        (project / "build" / "flasher_args.json").write_text(json.dumps({"write_flash_args": ["--flash-mode", "dio", "--flash-size", "32MB"], "flash_files": {"0x1000": "bootloader/bootloader.bin", "0x10000": "demo.bin"}}), encoding="utf-8")
        return root, project

    def test_flasher_schema_rejects_escaping_and_missing_files(self) -> None:
        root, project = self.fixture()
        args = project / "build" / "flasher_args.json"
        args.write_text(json.dumps({"write_flash_args": ["--flash_mode", "dio", "--flash_size", "32MB"], "flash_files": {"0x1000": "../outside.bin"}}), encoding="utf-8")
        with self.assertRaises(artifact.ArtifactError):
            artifact.load_flasher_args(project / "build")

    def test_flasher_schema_rejects_invalid_and_duplicate_normalized_offsets(self) -> None:
        root, project = self.fixture()
        args = project / "build" / "flasher_args.json"
        args.write_text(json.dumps({"write_flash_args": ["--flash_mode", "dio", "--flash_size", "32MB"], "flash_files": {"0xnothex": "demo.bin"}}), encoding="utf-8")
        with self.assertRaises(artifact.ArtifactError):
            artifact.load_flasher_args(project / "build")

    def test_flasher_write_options_reject_duplicates_and_non_32mb_size(self) -> None:
        root, project = self.fixture()
        args = project / "build" / "flasher_args.json"
        args.write_text(json.dumps({"write_flash_args": ["--flash_mode", "dio", "--flash-mode", "qio", "--flash_size", "32MB"], "flash_files": {"0x1000": "bootloader/bootloader.bin"}}), encoding="utf-8")
        with self.assertRaisesRegex(artifact.ArtifactError, "repeats write option"):
            artifact.load_flasher_args(project / "build")
        args.write_text(json.dumps({"write_flash_args": ["--flash-size", "16MB"], "flash_files": {"0x1000": "bootloader/bootloader.bin"}}), encoding="utf-8")
        with self.assertRaisesRegex(artifact.ArtifactError, "unsafe value"):
            artifact.load_flasher_args(project / "build")
        args.write_text(json.dumps({"write_flash_args": ["--flash_size", "32MB"], "flash_files": {"0x1000": "bootloader/bootloader.bin"}}), encoding="utf-8")
        self.assertEqual(artifact.load_flasher_args(project / "build")[0], ["--flash_size", "32MB"])
        args.write_text(json.dumps({"write_flash_args": ["--flash_mode", "dio", "--flash_size", "32MB"], "flash_files": {"0x1000": "demo.bin", "0x01000": "bootloader/bootloader.bin"}}), encoding="utf-8")
        with self.assertRaises(artifact.ArtifactError):
            artifact.load_flasher_args(project / "build")

    def test_fail_closed_target_and_safe_flash_bounds(self) -> None:
        root, project = self.fixture()
        sdkconfig = project / "sdkconfig"
        sdkconfig.write_text("CONFIG_ESP32P4_REV_MIN_100=y\nCONFIG_ESP32P4_SELECTS_REV_LESS_V3=y\n", encoding="utf-8")
        with self.assertRaisesRegex(artifact.ArtifactError, "target"):
            artifact.validate_build_config(sdkconfig, None, "rev1_3")
        args = project / "build" / "flasher_args.json"
        args.write_text(json.dumps({"write_flash_args": ["--flash_mode", "dio"], "flash_files": {"0x1000": "demo.bin"}}), encoding="utf-8")
        with self.assertRaisesRegex(artifact.ArtifactError, "flash_size"):
            artifact.load_flasher_args(project / "build")
        args.write_text(json.dumps({"write_flash_args": ["--erase-all", "--flash_size", "32MB"], "flash_files": {"0x1000": "demo.bin"}}), encoding="utf-8")
        with self.assertRaisesRegex(artifact.ArtifactError, "unsafe write option"):
            artifact.load_flasher_args(project / "build")
        (project / "build" / "demo.bin").write_bytes(b"")
        args.write_text(json.dumps({"write_flash_args": ["--flash_size", "32MB"], "flash_files": {"0x1000": "demo.bin"}}), encoding="utf-8")
        with self.assertRaisesRegex(artifact.ArtifactError, "empty"):
            artifact.load_flasher_args(project / "build")
        args.write_text(json.dumps({"write_flash_args": [], "flash_files": {}}), encoding="utf-8")
        with self.assertRaises(artifact.ArtifactError):
            artifact.load_flasher_args(project / "build")

    def test_packaging_writes_stable_relative_archive_contents(self) -> None:
        root, project = self.fixture()

        def fake_run(command: list[str], cwd: Path) -> None:
            self.assertEqual(command[:5], ["esptool", "--chip", "esp32p4", "merge-bin", "-o"])
            (cwd / "bin" / "merged-flash.bin").write_bytes(b"merged")

        with mock.patch.object(artifact, "run", side_effect=fake_run):
            archive = artifact.package_artifact(root, project, "v6.1.1", VARIANT, "0123456789abcdef")
        self.assertTrue(archive.is_file())
        with zipfile.ZipFile(archive) as output:
            names = output.namelist()
            self.assertIn("manifest.json", names)
            self.assertIn("SHA256SUMS", names)
            self.assertIn("flash.sh", names)
            self.assertIn("flash.bat", names)
            manifest = json.loads(output.read("manifest.json"))
            checksums = {path: digest for digest, path in (line.split("  ", 1) for line in output.read("SHA256SUMS").decode("utf-8").splitlines())}
            for name in names:
                if name != "SHA256SUMS":
                    self.assertIn(name, checksums)
                    self.assertEqual(checksums[name], artifact.sha256(Path(output.extract(name, root / "extracted"))))
        self.assertEqual(manifest["artifact_kind"], "source-built-example")
        self.assertEqual(manifest["schema_version"], 2)
        self.assertEqual(manifest["flash_size_bytes"], 32 * 1024 * 1024)
        self.assertFalse(manifest["factory_firmware"])
        self.assertEqual(manifest["variant"], "lcd-7")
        self.assertTrue(all(not Path(name).is_absolute() for name in names))
        self.assertNotIn(str(root), json.dumps(manifest))

    def test_reject_wrong_jd9365_amend(self):
        _, project = self.fixture()
        path = project / "components/gen_bmgr_codes"
        path.mkdir(parents=True)
        (path / "gen_board_device_config.c").write_text('.chip = "jd9365", .lcd_width = 800, .lcd_height = 1280,')
        (path / "CMakeLists.txt").write_text("boards/lcd_8_dsi_touch_a/lcd_mipi_dsi.c")
        variant = dict(resolution="800x1280", panel="JD9365", amend="lcd_8_dsi_touch_a")
        artifact.validate_panel(project, variant)
        with self.assertRaises(artifact.ArtifactError):
            artifact.validate_panel(project, dict(variant, amend="base"))

    def test_git_head_is_authoritative_and_mismatch_fails(self) -> None:
        root, _ = self.fixture()
        result = mock.Mock(stdout="actual-head\n")
        with mock.patch.dict("os.environ", {"GITHUB_SHA": "merge-sha"}), mock.patch.object(artifact.subprocess, "run", return_value=result) as run:
            self.assertEqual(artifact.verified_git_sha(root, "actual-head"), "actual-head")
        self.assertEqual(run.call_args.args[0][:3], ["git", "-C", str(root)])
        with mock.patch.object(artifact.subprocess, "run", return_value=result):
            with self.assertRaises(artifact.ArtifactError):
                artifact.verified_git_sha(root, "different-head")


if __name__ == "__main__":
    unittest.main(verbosity=2)
