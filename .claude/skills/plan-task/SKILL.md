---
name: plan-task
description: Analyse a new task and propose an implementation plan for approval before any code is written. Use at the start of every task or feature.
---

# Plan a task

Do not write or edit source code in this skill.

1. **Restate** the task in 2-3 sentences, in your own words.
2. **Inspect** the relevant code (read only) so the plan fits what exists.
3. **Assumptions and questions**: list what is unclear. If an answer changes the design, ask and stop.
4. **Options**: where a real design choice exists (data structure, error handling, API shape, algorithm), give 2-3 options with trade-offs (complexity, performance, testability, time) and a recommendation.
5. **Plan**: numbered steps, each small enough to build and test on its own. For each step name the test(s) that prove it.
6. **Edge cases** worth testing (empty input, limits, invalid data, concurrency if relevant).
7. **Wait for approval.** After approval, append the chosen option and the reason to `docs/DECISIONS.md`.
