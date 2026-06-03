#pragma once

#include "entry.h"

namespace til {

class Directory final : public Entry {
    std::vector<Entry*> entries;

public:
    Directory(const std::string& name);
    ~Directory() override;

    std::string displayName() const override;
    std::vector<Entry*> list() override;
    Directory* asDirectory() override;
    Entry* find(const std::string& n) const;

    void hide() override;
    void restore() override;
    void addEntry(Entry* entry);
    void replaceEntry(Entry* old, Entry* replacement);
    bool hideEntry(const std::string& n);
    bool restoreEntry(const std::string& n);
};
}  // namespace til