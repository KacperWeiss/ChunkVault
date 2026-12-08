# Project guide for Claude

chunkvault: a backup engine. C++17 client (CMake + GoogleTest, Windows/MSVC and Linux) and a Go server in `vaultd/`.
This is an **interview-preparation project**: the owner must be able to explain every line of the core code.

## Commands
- Configure: `cmake --preset vs2022`
- Build:     `cmake --build --preset debug`
- Test:      `ctest --preset debug`
- Run app:   `./build/vs2022/Debug/chunkvault.exe`
- Go server: `cd vaultd && go vet ./... && go test ./... && go run .`
- Format:    handled automatically by a hook after every edit (clang-format, `.clang-format`).

## Layout
- `include/chunkvault/` public headers, `src/` implementation: all logic goes into the `chunkvault_core` library.
- `app/main.cpp` stays thin: parse arguments, call the library, print output.
- `tests/` GoogleTest; one `*_test.cpp` per unit. Add new sources to `CMakeLists.txt` / `tests/CMakeLists.txt`.
- `vaultd/` Go module: storage server.
- `docs/PLAN.md` day-by-day plan; `docs/FORMAT.md`, `docs/PROTOCOL.md` specs; `docs/DECISIONS.md` decision log.

## How we work (important)
1. **[core] tasks in docs/PLAN.md are written by the owner.** For those: explain concepts, answer questions,
   review code, suggest tests, point out bugs. Do not write the implementation unless the owner explicitly asks
   for it in that message. **[assist]** tasks may be drafted by Claude.
2. **Understand before coding.** Restate the task, list assumptions and open questions. Ask instead of guessing.
3. **Plan, then wait.** Propose a short plan with options and a recommendation. No code until the plan is approved.
4. **Small steps, tests first.** Failing test → implement → build → run tests. Keep the build green.
5. **Record decisions** in `docs/DECISIONS.md`. Keep FORMAT.md / PROTOCOL.md in sync with the code.
6. **Review before commit.** Run the `pre-commit-review` skill before proposing a commit. Never push.

## Code rules
- C++17 only (no C++20 features). RAII, value semantics, `std::unique_ptr` for ownership, no raw `new`/`delete`.
- `const` by default, `[[nodiscard]]` where the result must be used, `noexcept` where true.
- Errors: exceptions for truly exceptional cases; `std::optional` or an explicit result type for expected failures.
  Validate all external input (files, network frames, paths on restore).
- Threads: every shared state has one clear owner or one mutex; document lock order; no detached threads.
- Platform code (WinAPI / POSIX) stays in `src/platform/`, behind one interface.
- No compiler warnings (`/W4 /WX`, `-Wall -Wextra -Werror`). Do not silence a warning without explaining why.
- Prefer the standard library over new dependencies; any new dependency needs approval.
- Go: `gofmt`, `go vet` clean; errors wrapped with `%w`; every goroutine has a way to stop.
