// Terminal.cpp
#include "Terminal.h"
#include <iostream>
#include <sstream>

Terminal::Terminal() {
    root = new Directory("root");
    path.push_back(root);
}

Terminal::~Terminal() {
    delete root;  // рекурсивно удалит всё
}

void Terminal::showHelp() const {
    std::cout << "Available commands:\n"
              << "  help          - show this help\n"
              << "  exit          - terminate program\n"
              << "  ls            - list current directory\n"
              << "  cd <dir>      - change directory (.. for parent)\n"
              << "  cat <file>    - show file content\n"
              << "  touch <file>  - create postponed file (type resolved on first edit)\n"
              << "  mkdir <dir>   - create new directory\n"
              << "  rm <name>     - hide entry (soft delete)\n"
              << "  restore <name>- restore hidden entry\n"
              << "  mv <old> <new>- rename entry\n"
              << "  edit <file>   - modify file content (polymorphic)\n";
}

bool Terminal::parseSingleArg(const std::vector<std::string>& args, std::string& out) {
    if (args.size() != 2) {
        std::cout << "Usage: " << args[0] << " <name>" << std::endl;
        return false;
    }
    out = args[1];
    return true;
}

bool Terminal::parseTwoArgs(const std::vector<std::string>& args, std::string& out1,
                            std::string& out2) {
    if (args.size() != 3) {
        std::cout << "Usage: " << args[0] << " <old> <new>" << std::endl;
        return false;
    }
    out1 = args[1];
    out2 = args[2];
    return true;
}

void Terminal::processCommand(const std::string& raw) {
    std::istringstream iss(raw);
    std::vector<std::string> tokens;
    std::string t;
    while (iss >> t) {
        tokens.push_back(t);
    }
    if (tokens.empty())
        return;

    const std::string& cmd = tokens[0];
    Directory* current = path.back();

    if (cmd == "help") {
        showHelp();
    } else if (cmd == "exit") {
        // будет обработано в run
    } else if (cmd == "ls") {
        current->ls();
    } else if (cmd == "cd") {
        std::string target;
        if (!parseSingleArg(tokens, target))
            return;
        if (target == "..") {
            if (path.size() > 1) {
                path.pop_back();
            } else {
                std::cout << "Already at root" << std::endl;
            }
        } else {
            Entry* entry = current->findEntry(target);
            if (entry && entry->isDirectory() && !entry->isHidden()) {
                path.push_back(entry->asDirectory());
            } else {
                std::cout << "Directory not found: " << target << std::endl;
            }
        }
    } else if (cmd == "cat") {
        std::string name;
        if (!parseSingleArg(tokens, name))
            return;
        Entry* entry = current->findEntry(name);
        if (entry && !entry->isHidden()) {
            entry->cat();
        } else {
            std::cout << "File not found: " << name << std::endl;
        }
    } else if (cmd == "touch") {
        std::string name;
        if (!parseSingleArg(tokens, name))
            return;
        if (current->findEntry(name)) {
            std::cout << "Entry already exists: " << name << std::endl;
            return;
        }
        PostponedFile* pf = new PostponedFile(name);
        current->addEntry(pf);
        std::cout << "Created postponed file: " << name << std::endl;
    } else if (cmd == "mkdir") {
        std::string name;
        if (!parseSingleArg(tokens, name))
            return;
        if (current->findEntry(name)) {
            std::cout << "Directory already exists: " << name << std::endl;
            return;
        }
        Directory* d = new Directory(name);
        current->addEntry(d);
        std::cout << "Created directory: " << name << std::endl;
    } else if (cmd == "rm") {
        std::string name;
        if (!parseSingleArg(tokens, name))
            return;
        Entry* entry = current->findEntry(name);
        if (entry && !entry->isHidden()) {
            entry->hide();
            std::cout << "Hidden: " << name << std::endl;
        } else {
            std::cout << "Entry not found: " << name << std::endl;
        }
    } else if (cmd == "restore") {
        std::string name;
        if (!parseSingleArg(tokens, name))
            return;
        Entry* entry = current->findEntry(name);
        if (entry && entry->isHidden()) {
            entry->restore();
            std::cout << "Restored: " << name << std::endl;
        } else {
            std::cout << "No hidden entry found: " << name << std::endl;
        }
    } else if (cmd == "mv") {
        std::string oldName, newName;
        if (!parseTwoArgs(tokens, oldName, newName))
            return;
        Entry* entry = current->findEntry(oldName);
        if (entry && !entry->isHidden()) {
            if (current->findEntry(newName)) {
                std::cout << "Entry with new name already exists: " << newName << std::endl;
                return;
            }
            entry->mv(newName);
            std::cout << "Renamed: " << oldName << " -> " << newName << std::endl;
        } else {
            std::cout << "Entry not found: " << oldName << std::endl;
        }
    } else if (cmd == "edit") {
        std::string name;
        if (!parseSingleArg(tokens, name))
            return;
        Entry* entry = current->findEntry(name);
        if (entry && !entry->isHidden()) {
            entry->edit();
        } else {
            std::cout << "File not found: " << name << std::endl;
        }
    } else {
        std::cout << "Unknown command. Type 'help' for list." << std::endl;
    }
}

void Terminal::run() {
    std::cout << "Virtual Terminal started. Type 'help' for commands.\n";
    std::string line;
    while (true) {
        std::cout << path.back()->getName() << "> ";
        std::getline(std::cin, line);
        if (line == "exit") {
            std::cout << "Exiting..." << std::endl;
            break;
        }
        processCommand(line);
    }
}