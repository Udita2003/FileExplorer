# 🎯 Project Demo – Simple File Explorer (C++17)

This document demonstrates how to use the **Simple File Explorer** — a C++17 console-based project that replicates common Linux shell functionalities for managing files and directories.

---

## 🏁 Starting the Program
```bash
.\file_explorer.exe
Output:
Simple File Explorer — Milestone 4 (search/grep/stat)
Type 'help' for commands.

[C:\Users\DELL\OneDrive\Desktop\FileExplorer]$

🧭 1. Navigation Commands
📂 List files and directories: ls
Output:
[D] src
[D] docs
    README.md
    file_explorer.exe
🌲 View directory structure (tree)
Output:

FileExplorer
├── [D] src
│   └── main.cpp
├── [D] docs
│   └── DEMO.md
└── README.md

🔄 Move between folders
cd src
pwd


Output:

C:\Users\DELL\OneDrive\Desktop\FileExplorer\src


Return to parent folder:

up

🗂️ 2. File Operations
📁 Create folder and file
mkdir testdir
cd testdir
touch a.txt


Output:

Directory created
Touched: a.txt

📄 Copy, move, or delete
cp a.txt ..\
mv a.txt moved.txt
rm moved.txt


Output:

Copy succeeded
Moved/renamed
Delete file moved.txt? (y/n): y
Deleted file

🔍 3. Search and Information
🔎 Find files by name
find *.txt


Output:

C:\Users\DELL\OneDrive\Desktop\FileExplorer\testdir\a.txt

🧠 Search content within files
grep include


Output:

C:\Users\DELL\OneDrive\Desktop\FileExplorer\src\main.cpp:1: #include <iostream>
C:\Users\DELL\OneDrive\Desktop\FileExplorer\src\main.cpp:9: #include <regex>
C:\Users\DELL\OneDrive\Desktop\FileExplorer\src\main.cpp:10: #include <chrono>

🧾 View file info
stat src/main.cpp


Output:

Path: C:\Users\DELL\OneDrive\Desktop\FileExplorer\src\main.cpp
Type: File
Size: 16007 bytes
Last modified: 2025-11-05 20:32:04
Permissions (owner): rw-

🆘 4. Help and Exit

Show all available commands:

help


Exit the program:

exit

🎓 Summary
Category	Command Examples	Description
Navigation	ls, cd, up, tree	Move and view directories
File Operations	mkdir, touch, cp, mv, rm	Manage files and folders
Search & Info	find, grep, stat	Locate and inspect files
Utilities	help, exit	View help or quit program

✅ Project Developed by:
Udita Rath
B.Tech – Computer Science & Engineering
Bhubaneswar, India
Capstone Project (Linux Systems Programming)

---

### ✅ What to Do Now
1. Create a folder named **`docs`** in your project.  
2. Inside it, create a new file **`DEMO.md`**.  
3. Paste the *entire* content of the second block above.  
4. Save the file, then push it to GitHub:
   ```bash
   git add docs/DEMO.md
   git commit -m "Added final demo documentation"
   git push origin main
