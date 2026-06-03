#pragma once

#include "entry.h"

namespace til {

class MultiLineFile final : public Entry {

    std::vector<std::string> lines;

public:
    MultiLineFile(const std::string& name);
    ~MultiLineFile() override;

    void display() const override;
    Entry* edit() override;

    void edit_line(int id, const std::string& text);
    void add_line(const std::string& text);
};
}  // namespace til
