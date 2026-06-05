// PostponedFile.cpp
#include "PostponedFile.h"
#include "Directory.h"
#include "SingleLineFile.h"
#include "MultiLineFile.h"
#include <iostream>
#include <limits>

PostponedFile::PostponedFile(const std::string& name) : Entry(name) {}

PostponedFile::~PostponedFile() {}

void PostponedFile::cat() const {
    std::cout << buffer << std::endl;
}

void PostponedFile::edit() {
    std::cout << "Current content: " << buffer << std::endl;
    std::cout << "Choose file type:\n";
    std::cout << "1 - Single line (SingleLineFile)\n";
    std::cout << "2 - Multi line (MultiLineFile)\n";
    std::cout << "Enter choice: ";

    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Entry* newFile = nullptr;
    if (choice == 1) {
        SingleLineFile* sf = new SingleLineFile(getName());
        sf->setContent(buffer);
        newFile = sf;
    } else if (choice == 2) {
        MultiLineFile* mf = new MultiLineFile(getName());
        if (!buffer.empty()) {
            mf->addLine(buffer);
        }
        newFile = mf;
    } else {
        std::cout << "Invalid choice. File remains postponed.\n";
        return;
    }

    Directory* parentDir = getParent();
    if (parentDir) {
        parentDir->removeEntry(this);
        parentDir->addEntry(newFile);
        delete this;  // удаляем себя
        std::cout << "File type resolved. Now it's a "
                  << (choice == 1 ? "single-line" : "multi-line") << " file.\n";
    } else {
        delete newFile;
        std::cout << "Error: file not attached to any directory.\n";
    }
}