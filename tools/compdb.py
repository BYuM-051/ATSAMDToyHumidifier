"""Map Arduino CLI sketch copies to the editable sources for VS Code."""
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
cache = root / "build/cache"
entries = json.loads((cache / "compile_commands.json").read_bytes())
for entry in entries:
    path = Path(entry["file"])
    if path.is_relative_to(cache / "sketch/src"):
        original = root / path.relative_to(cache / "sketch")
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
