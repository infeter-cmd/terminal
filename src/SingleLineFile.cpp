// SingleLineFile.cpp
#include "SingleLineFile.h"
#include <iostream>

SingleLineFile::SingleLineFile(const std::string& name) : Entry(name) {}

SingleLineFile::~SingleLineFile() {}

void SingleLineFile::cat() const {
    std::cout << content << std::endl;
}

void SingleLineFile::edit() {
    std::cout << "Current content: " << content << std::endl;
    std::cout << "Enter new content (single line): ";
    std::string newLine;
    std::getline(std::cin, newLine);
    content = newLine;
}

void SingleLineFile::setContent(const std::string& newContent) {
    content = newContent;
}