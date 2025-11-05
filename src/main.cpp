#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <algorithm>
#include <fstream>
#include <functional>
#include <sstream>
#include <regex>
#include <chrono>
#include <iomanip>

namespace fs = std::filesystem;

struct Entry { std::string name; bool isDir; };

std::vector<Entry> listDir(const fs::path& p) {
    std::vector<Entry> out;
    try {
        for (auto& de : fs::directory_iterator(p)) {
            out.push_back({ de.path().filename().string(), de.is_directory() });
        }
    } catch (...) {}
    std::sort(out.begin(), out.end(), [](const Entry& a, const Entry& b){
        if (a.isDir != b.isDir) return a.isDir;
        return a.name < b.name;
    });
    return out;
}

void previewFile(const fs::path& f, int maxLines=30) {
    try {
        std::ifstream in(f, std::ios::binary);
        if (!in) { std::cerr << "Cannot open file\n"; return; }
        std::string line; int cnt=0;
        while (cnt < maxLines && std::getline(in, line)) {
            std::cout << line << "\n";
            ++cnt;
        }
        if (!in.eof()) std::cout << "...(preview truncated)\n";
    } catch (...) { std::cerr << "Error reading file\n"; }
}

bool askYesNo(const std::string& q) {
    std::string ans;
    while (true) {
        std::cout << q << " (y/n): ";
        if (!std::getline(std::cin, ans)) return false;
        if (ans == "y" || ans == "Y") return true;
        if (ans == "n" || ans == "N") return false;
    }
}

bool copyRec(const fs::path& src, const fs::path& dst) {
    try {
        if (fs::is_regular_file(src)) {
            fs::create_directories(dst.parent_path());
            fs::copy_file(src, dst, fs::copy_options::overwrite_existing);
            return true;
        } else if (fs::is_directory(src)) {
            fs::create_directories(dst);
            for (auto& e : fs::recursive_directory_iterator(src)) {
                fs::path rel = fs::relative(e.path(), src);
                fs::path destPath = dst / rel;
                if (e.is_directory()) fs::create_directories(destPath);
                else fs::copy_file(e.path(), destPath, fs::copy_options::overwrite_existing);
            }
            return true;
        } else {
            std::cerr << "Unsupported source type\n";
            return false;
        }
    } catch (const std::exception& ex) {
        std::cerr << "Copy error: " << ex.what() << "\n";
        return false;
    }
}

std::string wildcardToRegex(const std::string& pat) {
    std::string r;
    r.reserve(pat.size()*2);
    r += '^';
    for (char c : pat) {
        if (c == '*') r += ".*";
        else if (c == '?') r += '.';
        else if (std::string(".^$+()[]{}|\\").find(c) != std::string::npos) {
            r += '\\'; r += c;
        } else r += c;
    }
    r += '$';
    return r;
}

std::vector<fs::path> findByName(const fs::path& root, const std::string& pattern) {
    std::vector<fs::path> out;
    try {
        std::regex rx(wildcardToRegex(pattern), std::regex::ECMAScript | std::regex::icase);
        for (auto& e : fs::recursive_directory_iterator(root)) {
            try {
                std::string name = e.path().filename().string();
                if (std::regex_match(name, rx)) out.push_back(e.path());
            } catch (...) {}
        }
    } catch (const std::exception& ex) {
        std::cerr << "Pattern error: " << ex.what() << "\n";
    }
    return out;
}

void grepText(const fs::path& root, const std::string& text) {
    size_t matches = 0;
    for (auto& e : fs::recursive_directory_iterator(root)) {
        try {
            if (!fs::is_regular_file(e.path())) continue;
            std::ifstream in(e.path(), std::ios::binary);
            if (!in) continue;
            std::string line;
            size_t lineno = 0;
            while (std::getline(in, line)) {
                ++lineno;
                if (line.find(text) != std::string::npos) {
                    std::cout << e.path().string() << ":" << lineno << ": " << line << "\n";
                    ++matches;
                }
            }
        } catch (...) {}
    }
    if (matches == 0) std::cout << "No matches found for \"" << text << "\"\n";
}

std::string permsToString(fs::perms p) {
    std::string s = "rwx";
    std::string out = "---";
    out[0] = ((p & fs::perms::owner_read) != fs::perms::none) ? 'r' : '-';
    out[1] = ((p & fs::perms::owner_write) != fs::perms::none) ? 'w' : '-';
    out[2] = ((p & fs::perms::owner_exec) != fs::perms::none) ? 'x' : '-';
    return out;
}

void showStat(const fs::path& p) {
    try {
        if (!fs::exists(p)) { std::cerr << "Not found\n"; return; }
        std::cout << "Path: " << p.string() << "\n";
        std::cout << "Type: " << (fs::is_directory(p) ? "Directory" : (fs::is_regular_file(p) ? "File" : "Other")) << "\n";
        if (fs::is_regular_file(p)) std::cout << "Size: " << fs::file_size(p) << " bytes\n";
        auto ftime = fs::last_write_time(p);
        auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
            ftime - fs::file_time_type::clock::now()
            + std::chrono::system_clock::now()
        );
        std::time_t t = std::chrono::system_clock::to_time_t(sctp);
        std::tm tm;
#ifdef _WIN32
        localtime_s(&tm, &t);
#else
        localtime_r(&t, &tm);
#endif
        std::cout << "Last modified: " << std::put_time(&tm, "%F %T") << "\n";
        try {
            auto status = fs::status(p);
            std::cout << "Permissions (owner): " << permsToString(status.permissions()) << "\n";
        } catch (...) {}
    } catch (const std::exception& ex) {
        std::cerr << "stat error: " << ex.what() << "\n";
    }
}

int main() {
    fs::path cwd = fs::current_path();
    std::cout << "Simple File Explorer — Milestone 4 (search/grep/stat)\n";
    std::cout << "Type 'help' for commands.\n\n";

    while (true) {
        std::cout << "[" << cwd.string() << "]$ ";
        std::string cmd;
        if (!std::getline(std::cin, cmd)) break;
        if (cmd.empty()) continue;
        if (cmd == "quit" || cmd == "exit") break;
        if (cmd == "help") {
            std::cout << "Commands:\n"
                      << " ls                        - list directory\n"
                      << " tree [depth]              - show tree (default 2)\n"
                      << " cd <dir>                  - change directory\n"
                      << " up                        - parent dir\n"
                      << " pwd                       - print working dir\n"
                      << " open <file>               - preview file (first 30 lines)\n"
                      << " mkdir <name>              - create directory\n"
                      << " touch <file>              - create empty file / update timestamp\n"
                      << " rm <path>                 - remove file or directory (asks if dir non-empty)\n"
                      << " cp <src> <dst>            - copy file or directory (recursive)\n"
                      << " mv <src> <dst>            - move or rename\n"
                      << " find <pattern>            - find files/dirs by name (supports * ?)\n"
                      << " grep <text>               - search text inside files recursively\n"
                      << " stat <path>               - show file/directory info\n"
                      << " quit | exit               - exit\n";
            continue;
        }

        // parse tokens (simple whitespace split)
        std::istringstream iss(cmd);
        std::vector<std::string> parts;
        std::string tok;
        while (iss >> tok) parts.push_back(tok);
        if (parts.empty()) continue;
        const std::string& a = parts[0];

        if (a == "pwd") { std::cout << cwd.string() << "\n"; continue; }
        if (a == "ls") {
            auto items = listDir(cwd);
            for (auto& e: items) std::cout << (e.isDir ? "[D] " : "    ") << e.name << "\n";
            continue;
        }
        if (a == "tree") {
            int maxDepth = 2;
            if (parts.size() >= 2) {
                try { maxDepth = std::stoi(parts[1]); } catch(...) { maxDepth = 2; }
            }
            std::function<void(const fs::path&, int, const std::string&)> printTree;
            printTree = [&](const fs::path& p, int curDepth, const std::string& prefix) {
                if (curDepth > maxDepth) return;
                auto items = listDir(p);
                for (size_t i=0; i<items.size(); ++i) {
                    bool last = (i+1==items.size());
                    std::cout << prefix << (last ? "└── " : "├── ")
                              << (items[i].isDir ? "[D] " : "    ") << items[i].name << "\n";
                    if (items[i].isDir && curDepth < maxDepth) {
                        printTree(p / items[i].name, curDepth+1, prefix + (last ? "    " : "│   "));
                    }
                }
            };
            std::cout << cwd.filename().string() << "\n";
            printTree(cwd, 1, "");
            continue;
        }
        if (a == "open") {
            if (parts.size() < 2) { std::cerr << "Usage: open <file>\n"; continue; }
            fs::path target = parts[1];
            if (target.is_relative()) target = cwd / target;
            if (fs::exists(target) && fs::is_regular_file(target)) previewFile(target);
            else std::cerr << "File not found: " << parts[1] << "\n";
            continue;
        }
        if (a == "cd") {
            if (parts.size() < 2) { std::cerr << "Usage: cd <dir>\n"; continue; }
            fs::path target = parts[1];
            if (target.is_relative()) target = cwd / target;
            try {
                if (fs::exists(target) && fs::is_directory(target)) cwd = fs::canonical(target);
                else std::cerr << "Not a directory: " << parts[1] << "\n";
            } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << "\n"; }
            continue;
        }
        if (a == "up") { if (cwd.has_parent_path()) cwd = cwd.parent_path(); continue; }
        if (a == "mkdir") {
            if (parts.size() < 2) { std::cerr << "Usage: mkdir <name>\n"; continue; }
            fs::path target = parts[1];
            if (target.is_relative()) target = cwd / target;
            try {
                if (fs::exists(target)) { std::cerr << "Already exists\n"; continue; }
                if (fs::create_directories(target)) std::cout << "Directory created\n";
                else std::cerr << "Failed to create directory\n";
            } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << "\n"; }
            continue;
        }
        if (a == "touch") {
            if (parts.size() < 2) { std::cerr << "Usage: touch <file>\n"; continue; }
            fs::path target = parts[1];
            if (target.is_relative()) target = cwd / target;
            try {
                std::ofstream out(target, std::ios::app);
                out.close();
                auto t = fs::file_time_type::clock::now();
                fs::last_write_time(target, t);
                std::cout << "Touched: " << target.filename().string() << "\n";
            } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << "\n"; }
            continue;
        }
        if (a == "rm") {
            if (parts.size() < 2) { std::cerr << "Usage: rm <path>\n"; continue; }
            fs::path target = parts[1];
            if (target.is_relative()) target = cwd / target;
            try {
                if (!fs::exists(target)) { std::cerr << "Not found\n"; continue; }
                if (fs::is_regular_file(target)) {
                    if (askYesNo("Delete file " + target.filename().string() + "?")) {
                        fs::remove(target);
                        std::cout << "Deleted file\n";
                    } else std::cout << "Aborted\n";
                } else if (fs::is_directory(target)) {
                    bool empty = fs::is_empty(target);
                    if (!empty) {
                        if (!askYesNo("Directory is not empty. Delete recursively " + target.filename().string() + "?")) {
                            std::cout << "Aborted\n"; continue;
                        }
                    } else {
                        if (!askYesNo("Delete directory " + target.filename().string() + "?")) {
                            std::cout << "Aborted\n"; continue;
                        }
                    }
                    uintmax_t removed = fs::remove_all(target);
                    std::cout << "Removed " << removed << " entries\n";
                } else {
                    std::cerr << "Unsupported type\n";
                }
            } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << "\n"; }
            continue;
        }
        if (a == "cp") {
            if (parts.size() < 3) { std::cerr << "Usage: cp <src> <dst>\n"; continue; }
            fs::path src = parts[1], dst = parts[2];
            if (src.is_relative()) src = cwd / src;
            if (dst.is_relative()) dst = cwd / dst;
            if (!fs::exists(src)) { std::cerr << "Source not found\n"; continue; }
            try {
                if (fs::is_directory(dst)) dst = dst / src.filename();
                if (copyRec(src, dst)) std::cout << "Copy succeeded\n";
                else std::cerr << "Copy failed\n";
            } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << "\n"; }
            continue;
        }
        if (a == "mv") {
            if (parts.size() < 3) { std::cerr << "Usage: mv <src> <dst>\n"; continue; }
            fs::path src = parts[1], dst = parts[2];
            if (src.is_relative()) src = cwd / src;
            if (dst.is_relative()) dst = cwd / dst;
            if (!fs::exists(src)) { std::cerr << "Source not found\n"; continue; }
            try {
                if (fs::exists(dst) && fs::is_directory(dst)) dst = dst / src.filename();
                fs::create_directories(dst.parent_path());
                fs::rename(src, dst);
                std::cout << "Moved/renamed\n";
            } catch (const std::exception& e) {
                try {
                    if (copyRec(src, dst)) {
                        uintmax_t removed = fs::remove_all(src);
                        (void)removed;
                        std::cout << "Moved via copy+delete\n";
                    } else std::cerr << "Move failed\n";
                } catch (const std::exception& e2) { std::cerr << "Move error: " << e2.what() << "\n"; }
            }
            continue;
        }

        // NEW: find, grep, stat
        if (a == "find") {
            if (parts.size() < 2) { std::cerr << "Usage: find <pattern>\n"; continue; }
            std::string pattern = parts[1];
            auto found = findByName(cwd, pattern);
            if (found.empty()) std::cout << "No matches\n";
            else for (auto& p : found) std::cout << p.string() << "\n";
            continue;
        }
        if (a == "grep") {
            if (parts.size() < 2) { std::cerr << "Usage: grep <text>\n"; continue; }
            std::string txt = parts[1];
            grepText(cwd, txt);
            continue;
        }
        if (a == "stat") {
            if (parts.size() < 2) { std::cerr << "Usage: stat <path>\n"; continue; }
            fs::path p = parts[1];
            if (p.is_relative()) p = cwd / p;
            showStat(p);
            continue;
        }

        std::cout << "Unknown command. Type 'help'.\n";
    }
    return 0;
}
