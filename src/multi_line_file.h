#pragma once

#include "entry.h"

namespace til {

struct MultiLineFile : Entry {

    std::vector<std::string> lines;

    MultiLineFile(const std::string& name);
    ~MultiLineFile() override;

    void display() const override;
    Entry* edit() override;

    void edit_line(int id, const std::string& text);
    void add_line(const std::string& text);
};
}  // namespace til
