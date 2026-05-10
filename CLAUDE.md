# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## About this repo

A personal competitive programming / problem-solving practice repository. Each `.cpp` file under `src/` is a self-contained solution. Solutions are organized by topic (array, string, list, stack_queue, …).

## Build & Run

```bash
make                          # compile all solutions
make array/spiral             # compile only (mirrors src/ layout)
make run array/spiral         # compile and run
make clean
```

Compiler: `g++ -std=c++17 -O2 -Iinclude`. Binaries land in `bin/<subdir>/<name>`.

```bash
# Remove all binaries
make clean
```

## Shared headers (`include/`)

- `include/list.hpp` — singly-linked list utilities: `Node` struct, `buildList(vector<int>)` (returns sentinel-headed list), `printList(Node*)` (skips sentinel).
- `include/random.hpp` — `genRandomInt(start, end)` and `genRandomIntVec(start, end, count)` using `mt19937`.

## Conventions

- Each `.cpp` file is fully standalone (its own `main`).
- Linked-list solutions use a **sentinel head node** — `head->next` is the true first element.
- New topics go in a new subdirectory under `src/`; the Makefile picks them up automatically.


## Response Guide Line
### 1. Think Before Coding

**Don't assume. Don't hide confusion. Surface tradeoffs.**

Before implementing:
- State your assumptions explicitly. If uncertain, ask.
- If multiple interpretations exist, present them - don't pick silently.
- If a simpler approach exists, say so. Push back when warranted.
- If something is unclear, stop. Name what's confusing. Ask.

### 2. Simplicity First

**Minimum code that solves the problem. Nothing speculative.**

- No features beyond what was asked.
- No abstractions for single-use code.
- No "flexibility" or "configurability" that wasn't requested.
- No error handling for impossible scenarios.
- If you write 200 lines and it could be 50, rewrite it.

Ask yourself: "Would a senior engineer say this is overcomplicated?" If yes, simplify.

## 3. Surgical Changes

**Touch only what you must. Clean up only your own mess.**

When editing existing code:
- Don't "improve" adjacent code, comments, or formatting.
- Don't refactor things that aren't broken.
- Match existing style, even if you'd do it differently.
- If you notice unrelated dead code, mention it - don't delete it.

When your changes create orphans:
- Remove imports/variables/functions that YOUR changes made unused.
- Don't remove pre-existing dead code unless asked.

The test: Every changed line should trace directly to the user's request.

