#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check whitespace before the directory has been initialized as Git."""

from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SKIP = {"GPL-2.0-only.txt", "Linux-syscall-note.txt", "MIT.txt"}
errors = []
for path in sorted(candidate for candidate in ROOT.rglob("*") if candidate.is_file()):
    if ".git" in path.parts or path.name in SKIP:
        continue
    try:
        lines = path.read_text(encoding="utf-8").splitlines()
    except UnicodeDecodeError:
        continue
    for number, line in enumerate(lines, 1):
        if line.rstrip() != line:
            errors.append(f"{path.relative_to(ROOT)}:{number}: trailing whitespace")
        if line.startswith(("<<<<<<<", "=======", ">>>>>>>")):
            errors.append(f"{path.relative_to(ROOT)}:{number}: conflict marker")
if errors:
    raise SystemExit("\n".join(errors))
print("whitespace: PASS")
