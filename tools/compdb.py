"""Map Arduino CLI sketch copies to the editable sources for VS Code."""
import json
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
cache = root / "build/cache"
entries = json.loads((cache / "compile_commands.json").read_bytes())
# Staged kernel files are compiled beside the .ino. Index their SDK originals.
kernel = {cache / "sketch" / Path(arg).name: root / arg for arg in sys.argv[1:]}
for entry in entries:
    path = Path(entry["file"])
    original = kernel.get(path)
    if path.is_relative_to(cache / "sketch/src"):
        original = root / path.relative_to(cache / "sketch")
    if original is not None:
        entry["file"] = str(original)
        entry["arguments"] = [
            str(original) if Path(arg) == path else arg
            for arg in entry["arguments"]
        ]
    compiler = Path(entry["arguments"][0])
    if compiler.with_suffix(".exe").is_file():
        entry["arguments"][0] = str(compiler.with_suffix(".exe"))

output = root / "build/compile_commands.json"
output.write_bytes((json.dumps(entries, indent=2) + "\n").replace("\n", "\r\n").encode())
