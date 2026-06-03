#pragma once

#include "entry.h"

namespace til {

class SingleLineFile final : public Entry {
    std::string content;

public:
    SingleLineFile(const std::string& name, const std::string& text);
    ~SingleLineFile() override;

    void display() const override;
    Entry* edit() override;

    void setContent(const std::string& new_content);
};
}  // namespace til