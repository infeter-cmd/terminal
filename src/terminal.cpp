#include "terminal.h"
#include "directory.h"
#include "unknown_type_file.h"
#include "entry.h"
#include <iostream>
#include <sstream>

namespace til {

Terminal::Terminal(Directory* rootDirectory) : root(rootDirectory) {
    path.push_back(root);
}

Directory* Terminal::cwd() const {
    return path.back();
}

std::string Terminal::prompt() const {
    std::string full_path;

    for (size_t i = 0; i < path.size(); ++i) {
        full_path += "/" + path[i]->getName();
    }
    return full_path;
}

void Terminal::run() {
    std::string input;
    std::cout << "\nText Editor Terminal. Type 'help' for commands name.\n";
    while (true) {
        std::cout << prompt();

        if (!std::getline(std::cin, input)) {
            std::cout << "\nAll the best!";
            break;
        }

        if (input.empty()) {
            continue;
        }

        std::istringstream iss(input);
        std::string cmd;
        iss >> cmd;

        if (cmd == "exit") {
            std::cout << "\nAll the best!";
            break;
        }

        else if (cmd == "help") {
            std::cout << "  ls                 - show the content of the current directory\n"
                      << "  cd <name|..>       - change a directory\n"
                      << "  cat <name>         - show a file content\n"
                      << "  touch <name>       - create a new file in the current directory\n"
                      << "  mkdir <name>       - create a new directory\n"
                      << "  rm <name>          - delete (hide) a file or directory\n"
                      << "  restore <name>     - restore the earlier hidden entity\n"
                      << "  mv <old> <new>     - rename a file or directory\n"
                      << "  edit <name>        - change the file content\n"
                      << "  exit               - exit\n";
        }

        else if (cmd == "ls") {
            for (Entry* entry : cwd()->list()) {
                std::cout << "  " << entry->displayName();
            }
            std::cout << "\n";
        }

        else if (cmd == "cd") {
            std::string dir_name;
            iss >> dir_name;

            if (dir_name.empty()) {
                std::cout << "Enter the command in the format cd <name|..>.\n";
                continue;
            }

            else if (dir_name == "..") {
                if (path.size() > 1) {
                    path.pop_back();
                } else {
                    std::cout << "This directory is the root directory.\n";
                }
            }

            else {
                Entry* entry = cwd()->find(dir_name);

                if (!entry) {
                    std::cout << "Directory: '" << dir_name << "' not found.\n";
                } else if (!entry->asDirectory()) {
                    std::cout << "'" << dir_name << "' is not a directory.\n";
                } else {
                    path.push_back(entry->asDirectory());
                }
            }
        }

        else if (cmd == "cat") {
            std::string file_name;
            iss >> file_name;

            if (file_name.empty()) {
                std::cout << "Enter the command in the format cat <name>.\n";
                continue;
            }

            Entry* entry = cwd()->find(file_name);

            if (!entry) {
                std::cout << "File '" << file_name << "' not found.\n";
            }

            else if (entry->asDirectory()) {
                std::cout
                    << "You cannot use the cat command to display the contents of a directory.\n";
            } else {
                entry->display();
            }
        }

        else if (cmd == "touch") {
            std::string file_name;
            iss >> file_name;

            if (file_name.empty()) {
                std::cout << "Enter the command in the format touch <name>.\n";
                continue;
            }

            else if (cwd()->find(file_name)) {
                std::cout << "'" << file_name << "' already exists.\n";
            }

            else {
                cwd()->addEntry(new UnknownTypeFile(file_name));
            }

        }

        else if (cmd == "mkdir") {
            std::string dir_name;
            iss >> dir_name;

            if (dir_name.empty()) {
                std::cout << "Enter the command in the format mkdir <name>.\n";
                continue;
            }

            else if (cwd()->find(dir_name)) {
                std::cout << "'" << dir_name << "' already exists.\n";
            }

            else {
                cwd()->addEntry(new Directory(dir_name));
            }

        }

        else if (cmd == "rm") {
            std::string name;
            iss >> name;

            Entry* entry = cwd()->find(name);

            if (name.empty()) {
                std::cout << "Enter the command in the format rm <name>.\n";
                continue;
            }

            else if (!cwd()->find(name)) {
                std::cout << "An entity with the name '" << name << "' not found.\n";
            }

            else {
                entry->hide();
                std::cout << "An entity '" << name << "' is hidden.\n";
            }
        }

        else if (cmd == "restore") {
            std::string name;
            iss >> name;

            Entry* entry = cwd()->find(name);

            if (name.empty()) {
                std::cout << "Enter the command in the format restore <name>.\n";
                continue;
            }

            else if (!cwd()->find(name)) {
                std::cout << "An entity with the name '" << name << "' not found.\n";
            }

            else {
                entry->restore();
                std::cout << "An entity '" << name << "' restored.\n";
            }
        }

        else if (cmd == "mv") {
            std::string old_name, new_name;
            iss >> old_name >> new_name;

            Entry* entry = cwd()->find(old_name);

            if (old_name.empty() || new_name.empty()) {
                std::cout << "Enter the command in the format mv <old> <new>.\n";
                continue;
            }

            else if (!cwd()->find(old_name)) {
                std::cout << "A file or directory named '" << old_name << "' not found.\n";
            }

            else if (cwd()->find(new_name)) {
                std::cout << "A file or directory named '" << new_name << "' already exists.\n";
            }

            else {
                entry->rename(new_name);
            }
        }

        else if (cmd == "edit") {
            std::string name;
            iss >> name;

            Entry* entry = cwd()->find(name);

            if (name.empty()) {
                std::cout << "Enter the command in the format edit <name>.\n";
                continue;
            }

            else if (entry->asDirectory()) {
                std::cout << "'" << name << "' is a directory.\n";
            }

            else {
                Entry* result = entry->edit();
                if (result != entry) {
                    cwd()->replaceEntry(entry, result);
                    delete entry;
                }
            }
        }

        else {
            std::cout << "Unknown command, try again.\n";
        }
    }
}

}  // namespace til