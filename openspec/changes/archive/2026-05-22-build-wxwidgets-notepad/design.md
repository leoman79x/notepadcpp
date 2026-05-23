## Context

The repository currently contains OpenSpec scaffolding and no application source. This change establishes the initial C++ desktop application: a simple Linux notepad with native windowing, text editing, clipboard behavior, and file open/save support.

Web research used for this design:

- wxWidgets installation docs state that Linux/Unix systems provide wxWidgets through wxGTK packages, and Debian/Ubuntu-style development installs use packages such as `libwxgtkX.Y-dev`.
- wxWidgets CMake docs recommend CMake with Ninja or Makefiles on Linux and describe using `find_package(wxWidgets REQUIRED COMPONENTS core base)` for applications.
- CMake FindwxWidgets docs provide a modern imported target, `wxWidgets::wxWidgets`, when available.
- wxWidgets hello-world docs establish the standard `wxApp`, `wxFrame`, `wxIMPLEMENT_APP`, menu, status bar, and `Bind()` application skeleton.
- `wxTextCtrl` docs cover multiline editing and note that standard cut, copy, paste, undo, and redo commands are handled by default when the control has focus.
- `wxFileDialog` docs cover native open/save dialogs, including `wxFD_OPEN`, `wxFD_FILE_MUST_EXIST`, `wxFD_SAVE`, and `wxFD_OVERWRITE_PROMPT`.

## Goals / Non-Goals

**Goals:**

- Build a small, maintainable Linux desktop notepad in C++ using wxWidgets.
- Use a native multiline text control for text input, selection, clipboard, and undo/redo behavior.
- Support New, Open, Save, Save As, Exit, and basic Edit menu commands.
- Track the current file path and dirty state so window titles and close/open prompts are clear.
- Use CMake target-based configuration suitable for current Linux C++ development.
- Document Linux dependency installation and build/run commands.

**Non-Goals:**

- Implement tabs, syntax highlighting, search/replace, printing, preferences, autosave, or session restore.
- Optimize for very large files or binary files.
- Add packaging formats such as `.deb`, AppImage, Flatpak, or Snap.
- Add cross-platform-specific polish beyond keeping wxWidgets APIs portable where convenient.

## Decisions

### Use wxWidgets wxGTK from system packages

Use the Linux distribution's wxGTK development package as the external GUI dependency. On Debian/Ubuntu-derived systems, document `libwxgtk3.2-dev` as the expected package, with wording that other distributions may use different wxGTK package names.

Rationale: this follows wxWidgets' Linux installation guidance, avoids vendoring GUI toolkit source into this test project, and keeps implementation focused on the app.

Alternatives considered: vendoring wxWidgets as a subdirectory would make builds more self-contained but add significant source/build weight; using another toolkit would conflict with the requested wxWidgets direction.

### Use CMake with target-based C++ configuration

Create a root `CMakeLists.txt` that defines one executable target, requires a modern C++ standard, finds `wxWidgets` with `core` and `base` components, and links the application target to wxWidgets. Prefer `wxWidgets::wxWidgets` when available from CMake's FindwxWidgets module.

Rationale: CMake is the standard Linux C++ build entry point, integrates well with Ninja/Makefiles, and keeps dependency discovery explicit. Target-level settings avoid global compiler/linker leakage.

Alternatives considered: a hand-written Makefile using `wx-config` would be simpler for one source file but scales poorly and is less IDE/tooling friendly; autoconf is unnecessary for a small test project.

### Implement the editor with `wxTextCtrl`

Use a single `wxTextCtrl` with multiline editing styles as the central widget inside a `wxFrame`. Attach it through a sizer so it expands with the resizable window.

Rationale: `wxTextCtrl` directly satisfies the required open/edit/save/select/copy/paste behavior with native GTK behavior and minimal code. The control already supports standard editing commands and dirty-state tracking.

Alternatives considered: `wxStyledTextCtrl` would enable editor features such as syntax highlighting and large-file-oriented editing, but it is unnecessary for a simple notepad and would add dependency and API surface.

### Use native menus and dialogs

Provide File and Edit menus with conventional accelerators. Use `wxFileDialog` for Open and Save As flows, `wxMessageBox` for unsaved-change prompts and errors, and a status bar for lightweight feedback.

Rationale: native menus/dialogs make the application feel correct on Linux desktops and align with wxWidgets examples. Standard IDs such as `wxID_OPEN`, `wxID_SAVE`, `wxID_COPY`, and `wxID_PASTE` should be used where possible.

Alternatives considered: toolbar-only controls would be less discoverable; custom file dialogs would add work without improving this simple app.

### Keep file handling intentionally plain text

Track the current path in the frame and load/save the visible text through wxWidgets text APIs. After successful load/save, clear the modified flag and update the title.

Rationale: the requested product is a plain notepad, not a document editor. This keeps behavior easy to reason about and easy to test manually.

Alternatives considered: custom `std::ifstream`/`std::ofstream` handling would allow tighter encoding control later, but `wxTextCtrl` file APIs are sufficient for the initial version.

## Risks / Trade-offs

- `wxTextCtrl` is not optimized for very large files -> Document that the initial app targets normal text files and leave large-file support for a future capability.
- wxGTK package names vary by distribution -> Document Debian/Ubuntu package names as examples and keep CMake dependency discovery authoritative.
- GUI behavior is harder to automate in headless CI -> Verify build automatically and cover open/edit/save behavior with manual smoke tests or future Xvfb-based GUI tests.
- Text encoding behavior may vary for unusual files -> Start with plain text behavior and surface load/save errors clearly; add explicit encoding support only if a requirement appears.

## Migration Plan

This is a new application in an otherwise empty project. Implementation can be rolled back by removing the added source, CMake, and documentation files.

## Open Questions

- Which Linux distributions are the primary targets beyond Debian/Ubuntu-derived systems?
- Should later work add packaging, installer metadata, or desktop integration files?
