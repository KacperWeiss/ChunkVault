"""PostToolUse hook: run clang-format on C++ files Claude has just edited.

Reads the hook JSON from stdin. Never blocks Claude: any problem is reported
on stderr and the hook exits 0.
"""
import glob
import json
import os
import shutil
import subprocess
import sys

CPP_EXTENSIONS = {".cpp", ".cc", ".cxx", ".hpp", ".hh", ".h", ".ipp"}
VS_CLANG_FORMAT = (
    r"C:\Program Files\Microsoft Visual Studio\*\*\VC\Tools\Llvm\x64\bin\clang-format.exe"
)


def find_clang_format():
    explicit = os.environ.get("CLANG_FORMAT")
    if explicit and os.path.isfile(explicit):
        return explicit
    on_path = shutil.which("clang-format")
    if on_path:
        return on_path
    # Fall back to the LLVM tools that ship with Visual Studio.
    matches = sorted(glob.glob(VS_CLANG_FORMAT))
    return matches[-1] if matches else None


def main():
    try:
        payload = json.load(sys.stdin)
    except json.JSONDecodeError:
        return 0
    path = (payload.get("tool_input") or {}).get("file_path", "")
    if os.path.splitext(path)[1].lower() not in CPP_EXTENSIONS or not os.path.isfile(path):
        return 0
    tool = find_clang_format()
    if not tool:
        print("format_cpp: clang-format not found, skipping", file=sys.stderr)
        return 0
    result = subprocess.run([tool, "-i", "--style=file", path], capture_output=True, text=True)
    if result.returncode != 0:
        print(f"format_cpp: clang-format failed: {result.stderr.strip()}", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
