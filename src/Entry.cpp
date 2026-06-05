// Entry.cpp
#include "Entry.h"
#include "Directory.h"

Entry::Entry(const std::string& name) : name(name), hidden(false), parent(nullptr) {}

Entry::~Entry() {}

std::string Entry::getName() const {
    return name;
}

void Entry::rename(const std::string& newName) {
    name = newName;
}

bool Entry::isHidden() const {
    return hidden;
}

void Entry::hide() {
    hidden = true;
}

void Entry::restore() {
    hidden = false;
}

Directory* Entry::getParent() const {
    return parent;
}

void Entry::setParent(Directory* p) {
    parent = p;
}

bool Entry::isDirectory() const {
    return false;
}

Directory* Entry::asDirectory() {
    return nullptr;
}

void Entry::ls() const {
    std::cout << name << (hidden ? " [hidden]" : "") << std::endl;
}

void Entry::cat() const {
    std::cout << "Error: cannot cat a directory" << std::endl;
}

void Entry::edit() {
    std::cout << "Error: cannot edit a directory" << std::endl;
}

void Entry::mv(const std::string& newName) {
    name = newName;
}