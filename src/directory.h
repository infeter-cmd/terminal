// Directory.h
#pragma once

#include "Entry.h"
#include <vector>

class Directory : public Entry {
private:
    std::vector<Entry*> children;

public:
    Directory(const std::string& name);
    virtual ~Directory();

    // Переопределения
    virtual bool isDirectory() const override;
    virtual Directory* asDirectory() override;
    virtual void ls() const override;
    virtual void cat() const override;
    virtual void edit() override;

    void addEntry(Entry* entry);
    void removeEntry(Entry* entry);
    Entry* findEntry(const std::string& name) const;  // поиск по имени (включая скрытые)
    const std::vector<Entry*>& getChildren() const;
};