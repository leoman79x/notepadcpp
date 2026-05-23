# desktop-notepad Specification

## Purpose

TBD - created by syncing change `build-wxwidgets-notepad`.

## Requirements

### Requirement: Linux wxWidgets build
The project SHALL provide a CMake-based Linux build that produces a wxWidgets desktop notepad executable.

#### Scenario: Build with wxWidgets development package installed

- **WHEN** a developer configures and builds the project on Linux with the wxWidgets development package installed
- **THEN** the build MUST produce a runnable notepad executable linked against wxWidgets core/base libraries

### Requirement: Resizable main window
The application SHALL open a single resizable main window containing a multiline text editor that fills the available client area.

#### Scenario: Launch application

- **WHEN** the user starts the notepad executable
- **THEN** a desktop window MUST appear with an empty editable text area

#### Scenario: Resize application window

- **WHEN** the user resizes the main window
- **THEN** the text editor MUST resize with the window and remain usable

### Requirement: Text editing
The application SHALL allow the user to enter, edit, delete, and select multiline text in the editor.

#### Scenario: Edit document text

- **WHEN** the user types, deletes, or inserts text in the editor
- **THEN** the editor MUST update the document contents and mark the document as modified

#### Scenario: Select text

- **WHEN** the user selects a range of text with keyboard or mouse input
- **THEN** the selected range MUST be visually indicated and available for edit commands

### Requirement: Clipboard and edit commands
The application SHALL provide standard edit operations for cut, copy, paste, select all, undo, and redo through conventional menu commands and keyboard shortcuts.

#### Scenario: Copy and paste selected text

- **WHEN** the user copies selected text and then pastes it into the editor
- **THEN** the pasted text MUST be inserted at the current caret position

#### Scenario: Cut selected text

- **WHEN** the user cuts selected text
- **THEN** the selected text MUST be removed from the document and placed on the clipboard

#### Scenario: Undo and redo an edit

- **WHEN** the user performs an edit, invokes undo, and then invokes redo
- **THEN** the document MUST first return to the pre-edit state and then return to the post-edit state

### Requirement: File opening
The application SHALL allow the user to open an existing text file through a native file dialog.

#### Scenario: Open existing text file

- **WHEN** the user chooses Open and selects an existing text file
- **THEN** the editor MUST replace its contents with the file contents and track that file as the current path

#### Scenario: Cancel open dialog

- **WHEN** the user chooses Open and cancels the file dialog
- **THEN** the current editor contents and current path MUST remain unchanged

### Requirement: File saving
The application SHALL allow the user to save the current document text to disk using Save and Save As actions.

#### Scenario: Save document with current path

- **WHEN** the document has a current path and the user chooses Save
- **THEN** the application MUST write the editor contents to that path and mark the document as unmodified

#### Scenario: Save untitled document

- **WHEN** the document has no current path and the user chooses Save
- **THEN** the application MUST prompt for a target path using a native Save As dialog

#### Scenario: Save As document

- **WHEN** the user chooses Save As and confirms a target path
- **THEN** the application MUST write the editor contents to the selected path, track that path as current, and mark the document as unmodified

### Requirement: Unsaved changes protection
The application SHALL prompt the user before discarding unsaved edits during New, Open, or Exit flows.

#### Scenario: Cancel destructive action with unsaved changes

- **WHEN** the document is modified and the user starts a New, Open, or Exit action but cancels the unsaved-changes prompt
- **THEN** the application MUST keep the current document open with its contents unchanged

#### Scenario: Save before destructive action

- **WHEN** the document is modified and the user chooses to save from the unsaved-changes prompt
- **THEN** the application MUST save successfully before continuing the requested New, Open, or Exit action

### Requirement: File operation feedback
The application SHALL report file open and save failures without silently discarding editor contents.

#### Scenario: Open fails

- **WHEN** the user selects a file that cannot be loaded
- **THEN** the application MUST show an error message and keep the previous document contents unchanged

#### Scenario: Save fails

- **WHEN** the application cannot write the document to the selected path
- **THEN** the application MUST show an error message and keep the document marked as modified

### Requirement: Build and run documentation
The project SHALL document Linux dependency installation and the commands needed to configure, build, and run the notepad application.

#### Scenario: Developer reads project documentation

- **WHEN** a developer opens the project documentation
- **THEN** it MUST identify wxWidgets/wxGTK development dependencies and provide CMake build/run commands
