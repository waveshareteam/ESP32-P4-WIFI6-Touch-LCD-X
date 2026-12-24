"""Combine the shared Markdown rules and LCD-X component ownership."""
import json
import sys
from pathlib import Path

sys.path.insert(0, ".ci-template/ci")
from product_config import load_defaults

print(json.dumps(load_defaults("markdown_audit", json.loads(Path(".github/product.json").read_text()))))
