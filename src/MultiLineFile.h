// MultiLineFile.h
#pragma once

#include "Entry.h"
#include <vector>

class MultiLineFile : public Entry {
private:
    std::vector<std::string> lines;

public:
    MultiLineFile(const std::string& name);
    virtual ~MultiLineFile();

    virtual void cat() const override;
    virtual void edit() override;

    void addLine(const std::string& line);
};