# LCD-X panel packages

[中文](ci-artifacts_ZH.md)

The [shared build](../.github/workflows/build.yml) packages the default examples. The [LCD-X workflow](../.github/workflows/lcd-x.yml) also builds Rev3.x packages for each screen with ESP-IDF v6.1.1. A full run covers examples 07–12 and the factory project for each model. Each ZIP records the product, screen, board amend, revision bounds, commit, offsets and checksums. These are development builds, separate from the [tested images](../firmware/).

For Windows use [Flash-CI-Firmware.cmd](Flash-CI-Firmware.cmd) from a clean tracking branch with one open, non-draft pull request at HEAD. Install Git, authenticated GitHub CLI, Python and esptool. The [helper](Flash-CI-Firmware.ps1) checks exact commit, model, port, artifact digest and manifest before writing. Select the model and port, confirm the displayed image, and keep the board connected. A full run must have produced all seven packages for the selected model. Run `Flash-CI-Firmware.cmd -ListOnly` to inspect the inventory offline.
