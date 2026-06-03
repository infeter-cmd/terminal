#include "directory.h"
#include "entry.h"
#include <iostream>

namespace til {

Directory::Directory(const std::string& name) : Entry(name) {
    std::cout << "Directory '" << name << "' successfully created.\n";
}

Directory::~Directory() {
    std::cout << "Delete directory '" << entry_name << "'.\n";
    for (auto e : entries) {
        delete e;
    }
}

void Directory::hide() {

    for (auto* child : entries) {
        if (!child->is_hidden()) {
            child->hide();
        }
    }
    Entry::hide();
}

void Directory::restore() {
    Entry::restore();

    for (auto* child : entries) {
        if (child->is_hidden()) {
            child->restore();
        }
    }
}

std::string Directory::displayName() const {
    return entry_name + "/";
}

std::vector<Entry*> Directory::list() {
    std::vector<Entry*> result;

    for (auto* e : entries) {
        if (!e->is_hidden()) {
            result.push_back(e);
        }
    }
    return result;
}

Directory* Directory::asDirectory() {
    return this;
}

void Directory::addEntry(Entry* entry) {
    entries.push_back(entry);
}

void Directory::replaceEntry(Entry* old, Entry* replacement) {
    for (size_t i = 0; i < entries.size(); ++i) {
        if (entries[i] == old) {
            entries[i] = replacement;
            return;
        }
    }
}

//
Entry* Directory::find(const std::string& n) const {
    for (auto* e : entries) {
        if (e->getName() == n) {
            return e;
        }

        if (e->is_hidden() && e->getName().substr(1) == n) {
            return e;
        }
    }
    return nullptr;
}

bool Directory::hideEntry(const std::string& n) {
    auto* entry = find(n);

    if (!entry || entry->is_hidden()) {
        return false;
    }

    entry->hide();
    return true;
}

bool Directory::restoreEntry(const std::string& n) {
    auto* entry = find(n);

    if (!entry || !entry->is_hidden()) {
        return false;
    }
    entry->restore();
    return true;
}

}  // namespace til
