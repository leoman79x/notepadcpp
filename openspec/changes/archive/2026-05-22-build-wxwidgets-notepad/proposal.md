## Why

This project needs a first usable Linux desktop application target: a simple notepad that can open, edit, and save text files. wxWidgets is a practical fit because it provides native Linux GUI controls while keeping the C++ codebase small and portable.

## What Changes

- Add a wxWidgets-based desktop notepad application for Linux.
- Provide a resizable main window with a multiline editable text area.
- Support opening existing text files and saving edits to disk.
- Support standard text selection, copy, paste, cut, undo, and redo behavior through the native text control.
- Add CMake-based build configuration for modern C++ development with wxWidgets.
- Add basic project documentation for Linux dependencies and build/run commands.

## Capabilities

### New Capabilities

- `desktop-notepad`: Defines the user-visible behavior for the Linux wxWidgets notepad application, including window behavior, text editing, file open/save, and clipboard interactions.

### Modified Capabilities

- None.

## Impact

- Adds initial C++ application source files and CMake project files.
- Adds a runtime dependency on wxWidgets core/base libraries and a development dependency on the Linux wxGTK development package.
- Establishes the first application behavior spec for this repository.
