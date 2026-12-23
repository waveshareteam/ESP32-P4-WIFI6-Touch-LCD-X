"""Extend shared discovery only for LCD-X panels and compile-only test overlays."""
import json
import os
import subprocess
import sys
from pathlib import Path


def template(script, *args):
    output = subprocess.check_output([sys.executable, f".ci-template/ci/{script}.py", *args])
    return json.loads(output)


def expand(route, config, displays, discover):
    idf, arduino = [], []
    for surface in ("esp_idf", "arduino"):
        scope = route[surface]
        if scope["mode"] == "none":
            continue
        selector = "all" if scope["mode"] == "all" else ",".join(scope["selectors"])
        for row in discover(surface.replace("_", "-"), selector):
            if surface == "arduino":
                # The shared workflow already builds the native 10.1-inch default.
                arduino.extend(dict(row, display=value) for value in (7, 8))
            elif row["path"] in displays["display_examples"]:
                idf.extend(dict(row, panel=v["slug"]) for v in displays["variants"])
            elif row["name"] in ("04_wifistation", "05_sdmmc"):
                idf.append(dict(row, panel="ci"))
    if route["factory_firmware"]:
        idf.extend(dict(path="examples/factory", name="factory", board=config["board_manager"]["board"],
                        idf=config["factory_firmware"]["esp_idf"], target=config["target"], panel=v["slug"])
                   for v in displays["variants"])
    return idf, arduino


def main():
    base = os.environ.get("BASE")
    args = ["--base", base, "--head", "HEAD"] if base and base.strip("0") else ["--all"]
    route = template("classify_changes", *args)
    config = json.loads(Path(".github/product.json").read_text())
    displays = json.loads(Path("examples/common/display-variants.json").read_text())
    rows = expand(route, config, displays, lambda surface, selector: template(
        "discover_examples", "--surface", surface, "--selector", selector)["include"])
    with open(os.environ["GITHUB_OUTPUT"], "a") as output:
        for name, matrix in zip(("idf", "arduino"), rows):
            print(f"{name}=" + json.dumps(matrix), file=output)


if __name__ == "__main__":
    main()
