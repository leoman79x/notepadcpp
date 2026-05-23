## 1. Project Setup

- [x] 1.1 Add a root `CMakeLists.txt` for a C++ wxWidgets executable target.
- [x] 1.2 Configure CMake to find wxWidgets `core` and `base` components and link them to the app target.
- [x] 1.3 Create the initial source directory and application entry point files.

## 2. Application Shell

- [x] 2.1 Implement a `wxApp` subclass using `wxIMPLEMENT_APP`.
- [x] 2.2 Implement the main `wxFrame` with a resizable default size and status bar.
- [x] 2.3 Add a multiline `wxTextCtrl` as the central editor and make it expand with the frame.

## 3. Menus And Editing

- [x] 3.1 Add File menu actions for New, Open, Save, Save As, and Exit with conventional accelerators.
- [x] 3.2 Add Edit menu actions for Undo, Redo, Cut, Copy, Paste, and Select All with conventional accelerators.
- [x] 3.3 Wire menu events to editor operations and update menu enabled states where wxWidgets does not handle them automatically.
- [x] 3.4 Track document modified state and update the window title for untitled, saved, and modified documents.

## 4. File Operations

- [x] 4.1 Implement New behavior that clears the editor after protecting unsaved changes.
- [x] 4.2 Implement Open using `wxFileDialog` with existing-file validation and safe failure handling.
- [x] 4.3 Implement Save for documents that already have a current path.
- [x] 4.4 Implement Save As using `wxFileDialog` with overwrite confirmation.
- [x] 4.5 Implement unsaved-change prompts for New, Open, and Exit with Save, Discard, and Cancel flows.
- [x] 4.6 Show clear error messages for failed open or save operations without discarding editor contents.

## 5. Documentation

- [x] 5.1 Add project documentation covering Linux wxWidgets/wxGTK development dependencies.
- [x] 5.2 Document CMake configure, build, and run commands for the notepad executable.
- [x] 5.3 Note the initial scope limits for plain text files and normal file sizes.

## 6. Verification

- [x] 6.1 Configure and build the project with CMake in an out-of-source build directory.
- [x] 6.2 Manually smoke test launch, resize, type, select, copy, paste, cut, undo, and redo.
- [x] 6.3 Manually smoke test New, Open, Save, Save As, cancel flows, unsaved-change prompts, and file operation error handling.
- [x] 6.4 Confirm the implementation satisfies `desktop-notepad` spec scenarios before archiving.
