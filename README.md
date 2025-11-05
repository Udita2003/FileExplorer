# 🗂️ Simple File Explorer (C++17 Console App)

A lightweight, console-based **File Explorer** built using **C++17 and the `<filesystem>` library**.  
This project lets you navigate, manage, and search files directly from the terminal — inspired by Linux shell commands but fully compatible with **Windows**.

---

## 🚀 Features
| Category | Commands | Description |
|-----------|-----------|-------------|
| **Navigation** | `ls`, `cd <dir>`, `up`, `pwd`, `tree [depth]` | List, change, and visualize directory structure |
| **File Operations** | `mkdir`, `touch`, `cp`, `mv`, `rm` | Create, copy, move, and delete files/directories |
| **File Viewing** | `open <file>` | Preview the first 30 lines of any text file |
| **Search & Info** | `find <pattern>`, `grep <text>`, `stat <path>` | Search files by name or content, and view metadata |
| **Help** | `help`, `quit`, `exit` | Show command list or exit program |

---

## 🖥️ Example Run
Simple File Explorer — Milestone 4 (search/grep/stat)
Type 'help' for commands.

[C:\Users\DELL\OneDrive\Desktop\FileExplorer]$ help
Commands:
ls - list directory
tree [depth] - show tree (default 2)
cd <dir> - change directory
up - parent dir
pwd - print working dir
open <file> - preview file (first 30 lines)
mkdir <name> - create directory
touch <file> - create empty file / update timestamp
rm <path> - remove file or directory (asks if dir non-empty)
cp <src> <dst> - copy file or directory (recursive)
mv <src> <dst> - move or rename
find <pattern> - find files/dirs by name (supports * ?)
grep <text> - search text inside files recursively
stat <path> - show file/directory info
quit | exit - exit

[C:\Users\DELL\OneDrive\Desktop\FileExplorer]$ find *.txt
C:\Users\DELL\OneDrive\Desktop\FileExplorer\testdir\a.txt

[C:\Users\DELL\OneDrive\Desktop\FileExplorer]$ stat src/main.cpp
Path: C:\Users\DELL\OneDrive\Desktop\FileExplorer\src/main.cpp
Type: File
Size: 16007 bytes
Last modified: 2025-11-05 20:32:04
Permissions (owner): rw-

[C:\Users\DELL\OneDrive\Desktop\FileExplorer]$ grep include
C:\Users\DELL\OneDrive\Desktop\FileExplorer\src\main.cpp:1: #include <iostream>
C:\Users\DELL\OneDrive\Desktop\FileExplorer\src\main.cpp:9: #include <regex>
C:\Users\DELL\OneDrive\Desktop\FileExplorer\src\main.cpp:10: #include <chrono>
C:\Users\DELL\OneDrive\Desktop\FileExplorer\src\main.cpp:11: #include <iomanip>


---

## 🧩 Technologies Used
- **Language:** C++17  
- **Libraries:** `<filesystem>`, `<regex>`, `<chrono>`, `<fstream>`  
- **IDE:** Visual Studio Code  
- **Compiler:** MinGW-w64 g++

---

## ⚙️ How to Build & Run (Windows)
1. Open **VS Code** or PowerShell in the project folder.  
2. Compile:
   ```bash
   g++ -std=gnu++17 -O2 -Wall src/main.cpp -o file_explorer.exe
3. Run:
        .\file_explorer.exe


📂 Project Structure
FileExplorer/
│
├── src/
│   └── main.cpp
│
├── docs/
│   └── DEMO.md
│
├── README.md
└── .gitignore


