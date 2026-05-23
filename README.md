# NotepadCPP

NotepadCPP is a small wxWidgets-based notepad application for Linux. It opens a native desktop window with a multiline text editor, standard edit commands, and file open/save actions.

## Dependencies

Install a C++ compiler, CMake, and wxWidgets development libraries for your distribution.

On Debian or Ubuntu-derived systems, the expected packages are:

```sh
sudo apt install build-essential cmake ninja-build libwxgtk3.2-dev
```

Other Linux distributions may use different wxGTK package names. The build uses CMake's `find_package(wxWidgets REQUIRED COMPONENTS core base)`, so CMake will report an error if the wxWidgets development files are not available.

## Build

Configure and build out of source with Ninja:

```sh
cmake -S . -B build -G Ninja
cmake --build build
```

If Ninja is not installed, omit `-G Ninja` and use the default generator for your system:

```sh
cmake -S . -B build
cmake --build build
```

## Run

Start the application from the build directory output:

```sh
./build/notepadcpp
```

## Initial Scope

This first version targets normal plain text files. It intentionally does not include tabs, syntax highlighting, search and replace, printing, autosave, session restore, packaging, or very-large-file optimizations.
