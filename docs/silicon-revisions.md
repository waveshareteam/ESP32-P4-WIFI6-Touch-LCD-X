# ESP32-P4 Silicon Revisions

[中文](silicon-revisions_ZH.md)

ESP32-P4 revisions below 3.0 and revisions 3.0 or later are separate build
targets in ESP-IDF. A single binary does not support both groups. This
repository defaults every first-party ESP-IDF example and its CI matrix to the
`rev3_x` profile used by current ESP32-P4-WIFI6-Touch-LCD-X boards.


Check with `esptool --chip esp32p4 --port PORT chip-id`. Choose silicon and panel separately. The two revision groups cannot share a binary.

| ESP32-P4 | sdkconfig | DSI PLL |
| --- | --- | --- |
| Rev3.x | `CONFIG_ESP32P4_REV_MIN_300=y` | XTAL |
| Rev1.x | `CONFIG_ESP32P4_SELECTS_REV_LESS_V3=y`, `CONFIG_ESP32P4_REV_MIN_100=y` | PLL_F20M |

For Rev1.3 use a fresh copy, select the [panel](../examples/esp-idf/README.md#panel-selection) and run this command in the example directory.

```sh
idf.py -B build-rev1_3 -DSDKCONFIG=build-rev1_3/sdkconfig -DSDKCONFIG_DEFAULTS="sdkconfig.defaults;components/gen_bmgr_codes/board_manager.defaults;../../common/revisions/rev1_3.defaults" build
```

For the factory project append `;sdkconfig.defaults.rev1_3` after its stylesheet in [the factory command](../examples/factory/). This profile selects 200 MHz PSRAM and disables the ISP pipeline controller. Arduino and the [Windows package helper](ci-artifacts.md) target Rev3.x.
