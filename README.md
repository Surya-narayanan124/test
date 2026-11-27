# BufferOverflowLab — Source Scanner + Code Editor

## Features
- Upload C++ source/header files: `.cpp`, `.cc`, `.cxx`, `.h`, `.hpp`, `.hh`, `.txt`.
- Paste or type code in the built-in editor.
- Static heuristic checks for `gets`, `strcpy`, `strcat`, `sprintf`/`vsprintf`, unbounded `scanf("%s")`, and `memcpy` review.
- Findings show line, severity, explanation, and recommendation.
- Download JSON report.
- Source is read as text; it is never compiled or executed by the scanner.
- Maximum source size: 1 MB.

## Requirements
Windows 10/11 and MSYS2 UCRT64 GCC.

In MSYS2 UCRT64:
```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
g++ --version
```
Add `C:\\msys64\\ucrt64\\bin` to the existing Windows User `Path` variable. Open a new PowerShell window.

## Build from the project root
```powershell
g++ -std=c++17 -Wall -Wextra backend/main.cpp backend/analyzer.cpp -o BufferOverflowLab.exe -lws2_32
```
If PATH is not fixed yet:
```powershell
& "C:\\msys64\\ucrt64\\bin\\g++.exe" -std=c++17 -Wall -Wextra backend/main.cpp backend/analyzer.cpp -o BufferOverflowLab.exe -lws2_32
```

## Run
```powershell
.\\BufferOverflowLab.exe
```
Keep the terminal open and visit http://127.0.0.1:8080. Run from the folder containing `backend`, `frontend`, and `samples`.

## Workflow
1. Upload a source file or type/paste code.
2. Click **Scan source code**.
3. Review line numbers, severity, explanation, and suggested fix.
4. Download the JSON report.

## Troubleshooting
- `g++ is not recognized`: add `C:\\msys64\\ucrt64\\bin` to the existing User `Path`, then restart PowerShell. If needed use the direct compiler command above.
- `Server start failed`: close another running copy or check port 8080.
- `Frontend file missing`: start the executable from the project root.
- `winsock2.h` missing: use the MSYS2 UCRT64 MinGW compiler.

## Limitations
This is a small regex-based educational scanner, not a full C++ parser or commercial SAST product. It can miss bugs and produce false positives (including code-like text in comments or strings). `memcpy` is a manual-review warning, not automatically a vulnerability. A clean scan does not prove security. Review findings manually and use compiler warnings, tests, and secure coding practices.
