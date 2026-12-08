---
name: pre-commit-review
description: Review the current uncommitted changes before a commit - build, tests, then an independent code review by the cpp-reviewer subagent. Use before proposing any commit.
---

# Pre-commit review

1. `cmake --build --preset debug` - must succeed with no warnings.
2. `ctest --preset debug` - all tests must pass.
3. Delegate a review of `git diff` (staged and unstaged) to the **cpp-reviewer** subagent.
4. Report findings grouped as **must fix / should fix / nit**, each with file:line.
5. Fix only the must-fix items without asking; ask about the rest.
6. Propose a commit message (imperative subject of max ~70 chars, body explaining *why*). Do not commit until approved. Never push.
