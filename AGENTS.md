# AGENTS.md — Scrabble3D

## Project

- Qt 6 application: C++17 (`*.cpp`, `*.h`) and QML (`*.qml`), configured with `QScrabble.pro`.
- `GamePlay` is exposed to QML and coordinates gameplay, models, networking, and downloads.
- Game logic is split across `board`, `move`, `dictionary`, `computemove`, and the Qt models.
- Work on a dedicated branch. Do not change the architecture, toolchain, or protocol without an explicit request.

## Build and tests

- Prefer an out-of-source build directory:

  ```bash
  mkdir -p /tmp/scrabble3d-build && cd /tmp/scrabble3d-build
  qmake6 /path/to/the/repository/QScrabble.pro
  make -j2
  ```

- Full builds require at least Qt 6 Core, Widgets, Network, Concurrent, Qml, Quick, and Quick 3D.
- There is no integrated test suite yet. For every fix, run a targeted regression test or a reproducible harness, then compile the modified files.
- Never claim that a check passed without reading its output. Document checks that could not run and explain why.

## Correction rules

- Keep diffs minimal and match the existing style; read callers before changing an interface.
- Initialize every scalar and pointer. Define Qt object ownership or explicit destruction clearly.
- Validate external data at its boundary: network messages, `QSettings` saves, downloaded files, and methods exposed to QML.
- Before accessing a `QList`/`QVector`, check both bounds: `index >= 0 && index < count`.
- Do not use `qFatal` for invalid input or recoverable errors.
- Preserve save-game compatibility and verify a save/load round trip whenever that code changes.
- Do not store plaintext passwords or ignore SSL errors. Validate TLS compatibility with the server before changing the protocol.
- For ZIP archives, reject absolute paths, `..` components, and symbolic links; check writes, extraction results, and size limits.
- In QML, use explicit imports and avoid new implicit dependencies on `id` values from other files.
- Do not refactor adjacent code or remove apparently unused code without a request.

## Comments and documentation

- Write new comments and documentation in English so that changes can be contributed upstream.

## Definition of done

- Demonstrate the corrected behavior with a targeted test or execution.
- Compile the touched files; run the full build when dependencies are available.
- Review `git diff --check` and `git status`, with no generated artifacts in the repository.
- Do not commit or push without an explicit request.
