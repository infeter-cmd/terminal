// MultiLineFile.cpp
#include "MultiLineFile.h"
#include <iostream>

MultiLineFile::MultiLineFile(const std::string& name) : Entry(name) {}

MultiLineFile::~MultiLineFile() {}

void MultiLineFile::cat() const {
    for (const auto& line : lines) {
        std::cout << line << std::endl;
    }
}

void MultiLineFile::edit() {
    std::cout << "Current content:" << std::endl;
    cat();
    std::cout << "Enter new lines (empty line to finish):" << std::endl;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty())
            break;
        lines.push_back(line);
    }
}

void MultiLineFile::addLine(const std::string& line) {
    lines.push_back(line);
}