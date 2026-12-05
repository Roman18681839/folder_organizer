# Folder Organizer (C++)

A small Windows console program that groups the files in one chosen folder by type. It only looks at files directly inside the folder you enter; it does not scan subfolders. It first shows a preview and moves files only if you type `Y`.

## Open in VS Code

1. Open VS Code.
2. Choose **File → Open Folder...** and select this `folder-organizer` folder.
3. Open **Terminal → New Terminal**.
4. Check that the C++ compiler is installed by typing `g++ --version`. VS Code is the editor; on Windows, install a compiler such as MinGW-w64/MSYS2 if `g++` is not recognized.
5. Press **Ctrl+Shift+B** to build. This creates `organizer.exe` in this folder.
6. In the terminal, run `./organizer.exe` (PowerShell also accepts `./organizer.exe`).
7. Enter the full path of a test folder, review the preview, and type `Y` only if you want to move those files.

Try it first on a temporary folder with a few copied files.

## What the program makes

Inside the folder you choose, it creates `Organized by type` with subfolders such as `Images`, `Documents`, `Videos`, `Audio`, `Archives`, `Code`, and `Other`. If a destination filename already exists, it adds a number like `(2)` so the existing file is kept.
