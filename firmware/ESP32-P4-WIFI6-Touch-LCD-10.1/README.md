# ESP32-P4-WIFI6-Touch-LCD-10.1 Firmware

[English](README.md) | [简体中文](README_ZH.md)

Factory firmware for ESP32-P4-WIFI6-Touch-LCD-10.1. The BIN is a merged image flashed at `0x0`; the date in its file name identifies the version.

| File | Purpose |
| --- | --- |
| [ESP32-P4-WIFI6-Touch-LCD-10.1_FactoryOnly_20261105.bin](ESP32-P4-WIFI6-Touch-LCD-10.1_FactoryOnly_20261105.bin) | Restore the demo on ESP32-P4 Rev3.1 or later in the Rev3.x series |

Run these commands in this directory, replacing `PORT` with the board's serial port. Erasing flash removes existing settings and user data.

```bash
python -m pip install esptool
esptool --chip esp32p4 --port PORT erase-flash
esptool --chip esp32p4 --port PORT write-flash 0x0 ESP32-P4-WIFI6-Touch-LCD-10.1_FactoryOnly_20261105.bin
```

Factory firmware source: [`examples/factory`](../../examples/factory/).
