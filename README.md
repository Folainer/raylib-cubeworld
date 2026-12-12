# raylib-cubeworld

## Build on Windows with MinGW

The VS Code configuration uses the compiler and raylib source bundled in the
standard raylib Windows package:

- Compiler: `C:/raylib/w64devkit/bin/g++.exe`
- Header and library: `C:/raylib/raylib/src`

If you installed raylib elsewhere, update the paths in
`scripts/build.ps1`, `.vscode/tasks.json`, and `.vscode/c_cpp_properties.json`.
First run the VS Code task **Rebuild raylib library** once to rebuild the
bundled library with the matching compiler. Then choose **Terminal > Run Build
Task** to build the game. The build script recursively compiles every `.cpp`
file under `src`; headers are included by those source files. The rebuild task
replaces `libraylib.a` in `C:/raylib/raylib/src`.

The task links raylib with the Windows OpenGL, GDI, and multimedia libraries.
If `g++.exe`, `make.exe`, or `raylib.h` cannot be found, check that the raylib
Windows package is installed at `C:/raylib` or update the paths above.
