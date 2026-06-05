// Directory.cpp
#include "Directory.h"
#include <algorithm>
#include <iostream>

Directory::Directory(const std::string& name) : Entry(name) {}

Directory::~Directory() {
    for (Entry* child : children) {
        delete child;
    }
}

bool Directory::isDirectory() const {
    return true;
}

Directory* Directory::asDirectory() {
    return this;
}

void Directory::ls() const {
    for (const Entry* child : children) {
        if (!child->isHidden()) {
            child->ls();
        }
    }
}

void Directory::cat() const {
    std::cout << "Error: cannot cat a directory" << std::endl;
}

void Directory::edit() {
    std::cout << "Error: cannot edit a directory" << std::endl;
}

void Directory::addEntry(Entry* entry) {
    if (entry) {
        entry->setParent(this);
        children.push_back(entry);
    }
}

void Directory::removeEntry(Entry* entry) {
    auto it = std::find(children.begin(), children.end(), entry);
    if (it != children.end()) {
        children.erase(it);
    }
}

Entry* Directory::findEntry(const std::string& name) const {
    for (Entry* child : children) {
        if (child->getName() == name) {
            return child;
        }
    }
    return nullptr;
}

const std::vector<Entry*>& Directory::getChildren() const {
    return children;
}