#!/usr/bin/env python3
"""Deterministic policy checks for LCD-X profiles, artifacts, and CI routing."""
from __future__ import annotations

import json
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
ARDUINO_SKETCHES = (
    'examples/arduino/examples/01_HelloWorld/01_HelloWorld.ino',
    'examples/arduino/examples/02_AsciiTable/02_AsciiTable.ino',
    'examples/arduino/examples/03_Drawing_board/03_Drawing_board.ino',
    'examples/arduino/examples/04_LVGLV9_Arduino/04_LVGLV9_Arduino.ino',
    'examples/arduino/examples/05_GFX_ESPWiFiAnalyzer/05_GFX_ESPWiFiAnalyzer.ino',
    'examples/arduino/examples/06_Camera_Preview/06_Camera_Preview.ino',
    'examples/arduino/examples/07_Camera_ISP_Tuning/07_Camera_ISP_Tuning.ino',
    'examples/arduino/examples/08_SD_Card/08_SD_Card.ino',
    'examples/arduino/examples/09_Audio_Playback/09_Audio_Playback.ino',
    'examples/arduino/examples/10_Mic_Record/10_Mic_Record.ino',
)


class RepositoryPolicyTests(unittest.TestCase):
    def test_revision_overlays_and_rev3_example_defaults(self) -> None:
        rev1 = (ROOT / 'examples/common/revisions/rev1_3.defaults').read_text(encoding='utf-8')
        rev3 = (ROOT / 'examples/common/revisions/rev3_x.defaults').read_text(encoding='utf-8')
        self.assertIn('CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y', rev1)
        self.assertIn('CONFIG_ESP32P4_REV_MIN_100=y', rev1)
        self.assertIn('# CONFIG_ESP32P4_SELECTS_REV_LESS_V3 is not set', rev3)
        self.assertIn('CONFIG_ESP32P4_REV_MIN_300=y', rev3)
        for setting in ('CONFIG_BOOTLOADER_LOG_LEVEL_ERROR=y', 'CONFIG_BOOTLOADER_LOG_LEVEL=1'):
            self.assertIn(setting, rev3)
            self.assertNotIn(setting, rev1)
        projects = sorted(
            path.parent
            for path in (ROOT / 'examples/esp-idf').glob('*/CMakeLists.txt')
            if (path.parent / 'main').is_dir()
        )
        self.assertEqual(len(projects), 12)
        for project in projects:
            defaults = (project / 'sdkconfig.defaults').read_text(encoding='utf-8')
            self.assertIn('# CONFIG_ESP32P4_SELECTS_REV_LESS_V3 is not set', defaults)
            self.assertIn('CONFIG_ESP32P4_REV_MIN_300=y', defaults)
            self.assertIn('CONFIG_BOOTLOADER_LOG_LEVEL_ERROR=y', defaults)
            self.assertIn('CONFIG_BOOTLOADER_LOG_LEVEL=1', defaults)
            self.assertNotIn('CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y', defaults)
            self.assertNotRegex(defaults, r'CONFIG_ESP32P4_REV_MIN_(?:0|1|100)=y')
        target_defaults = '\n'.join(
            path.read_text(encoding='utf-8')
            for path in sorted((ROOT / 'examples/esp-idf').glob('*/sdkconfig.defaults.esp32p4'))
        )
        self.assertNotIn('CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y', target_defaults)
        self.assertNotRegex(target_defaults, r'CONFIG_ESP32P4_REV_MIN_(?:0|1|100)=y')
        self.assertEqual(
            (ROOT / 'examples/esp-idf/11_esp_brookesia_phone/partitions.csv').read_text(encoding='utf-8'),
            '# Name,   Type, SubType, Offset,  Size, Flags\n'
            '# Note: if you have increased the bootloader size, make sure to update the offsets to avoid overlap\n'
            'nvs,      data, nvs,     ,         0x6000,\n'
            'phy_init, data, phy,     ,         0x1000,\n'
            'factory,  app,  factory, ,         15M,\n',
        )
        for relative in ('docs/silicon-revisions.md', 'docs/silicon-revisions_ZH.md'):
            revision_docs = (ROOT / relative).read_text(encoding='utf-8')
            for required in ('CONFIG_ESP32P4_REV_MIN_100=y', 'CONFIG_ESP32P4_REV_MIN_300=y', 'PLL_F20M', 'XTAL'):
                self.assertIn(required, revision_docs)

    def test_arduino_surface_and_touch_ci_contract(self) -> None:
        self.assertEqual(tuple(sorted(ARDUINO_SKETCHES)), ARDUINO_SKETCHES)
        for relative in ARDUINO_SKETCHES:
            self.assertTrue((ROOT / relative).is_file())
        displays = ROOT / 'examples/arduino/libraries/board_config'
        self.assertTrue(displays.is_dir())
        self.assertTrue((ROOT / 'examples/arduino/libraries/GFX_Library_for_Arduino').is_dir())
        self.assertFalse((ROOT / 'examples/arduino/libraries/lcd_x').exists())
        gt911_header = (displays / 'gt911.h').read_text(encoding='utf-8')
        gt911_source = (displays / 'gt911.cpp').read_text(encoding='utf-8')
        self.assertRegex(gt911_header, r'#define\s+EXAMPLE_PIN_NUM_TOUCH_RST\s+\(GPIO_NUM_NC\)')
        self.assertRegex(gt911_header, r'#define\s+EXAMPLE_PIN_NUM_TOUCH_INT\s+\(GPIO_NUM_NC\)')
        self.assertRegex(gt911_header, r'#define\s+ESP_LCD_TOUCH_IO_I2C_GT911_ADDRESS\s+\(0x5D\)')
        self.assertRegex(gt911_header, r'#define\s+ESP_LCD_TOUCH_IO_I2C_GT911_ADDRESS_BACKUP\s+\(0x14\)')
        self.assertRegex(
            gt911_source,
            r'(?s)i2c_master_probe\(port\.bus, ESP_LCD_TOUCH_IO_I2C_GT911_ADDRESS, 100\).*?'
            r'i2c_master_probe\(port\.bus, ESP_LCD_TOUCH_IO_I2C_GT911_ADDRESS_BACKUP, 100\)',
        )
        self.assertIn('ESP_LCD_TOUCH_IO_I2C_GT911_CONFIG_WITH_ADDRESS(address)', gt911_source)
        self.assertIn('.dev_addr = (_address)', gt911_header)
        example_sources = '\n'.join((ROOT / relative).read_text(encoding='utf-8') for relative in ARDUINO_SKETCHES)
        self.assertNotIn('gpio_isr_handler_add', example_sources)
        self.assertNotIn('attachInterrupt(', example_sources)
        lvgl_properties = (ROOT / 'examples/arduino/libraries/lvgl/library.properties').read_text(encoding='utf-8')
        self.assertRegex(lvgl_properties, r'(?m)^name=lvgl$')
        self.assertRegex(lvgl_properties, r'(?m)^version=9\.3\.0$')
        lv_conf = (ROOT / 'examples/arduino/libraries/lv_conf.h').read_text(encoding='utf-8')
        self.assertRegex(lv_conf, r'(?m)^#if\s+1\b.*enable')
        self.assertNotIn('LV_CONF_SKIP', lv_conf)

    def test_ci_firmware_gui_binds_final_selected_port(self) -> None:
        flasher = (ROOT / 'docs/Flash-CI-Firmware.ps1').read_text(encoding='utf-8')
        self.assertIn('$portBox.Text=$Port', flasher)
        self.assertNotIn('$portBox.Text=$state.Port', flasher)
        self.assertIn("[string]$Profile = 'rev3_x'", flasher)
        self.assertIn("if ($Profile -ne 'rev3_x')", flasher)
        self.assertIn('inventory=21 (18 example rev3_x artifacts; 3 maintained rev3_x artifacts)', flasher)
        self.assertIn("Example = 'examples/factory'", flasher)
        self.assertIn('$manifest.idf_version -eq $Item.IdfVersion', flasher)

    def test_panel_inventory(self):
        display = json.loads((ROOT / "examples/common/display-variants.json").read_text())
        firmware = json.loads((ROOT / "firmware/manifest.json").read_text())
        models = {p["model"]: p for p in firmware["products"]}
        self.assertEqual(len(models), 3)
        self.assertEqual(len(display["display_examples"]), 6)
        self.assertEqual({v["product"] for v in display["variants"]}, set(models))
        for variant in display["variants"]:
            model = variant["product"]
            for path in models[model]["files"]:
                self.assertTrue((ROOT / path).is_file())
                self.assertTrue(path.startswith(f"firmware/{model}/{model}_FactoryOnly_"))
            overlay = ROOT / "examples/factory" / ("sdkconfig.defaults." + variant["slug"])
            self.assertIn(variant["stylesheet"] + "=y", overlay.read_text())

    def test_board_and_lvgl(self):
        product = json.loads((ROOT / ".github/product.json").read_text())
        self.assertEqual(product["board_manager"]["board"], "esp32_p4_wifi6_touch_lcd_x")
        self.assertEqual(product["esp_idf"]["versions"], [product["factory_firmware"]["esp_idf"]])
        for project in [*ROOT.glob("examples/esp-idf/*/main"), ROOT / "examples/factory/main"]:
            manifest = (project / "idf_component.yml").read_text()
            self.assertIn('waveshare/waveshare_boards: "0.3.9"', manifest)
            if project.parent.name[:2] in ("07", "08", "09", "10", "11", "12") or project.parent.name == "factory":
                manifests = [project / "idf_component.yml", *project.parent.glob("components/brookesia_core/idf_component.yml")]
                self.assertRegex("".join(p.read_text() for p in manifests), r'lvgl/lvgl:\s*(?:#[^\n]*\s*)?version: "9\.')


if __name__ == "__main__":
    unittest.main()
