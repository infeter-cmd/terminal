// SingleLineFile.h
#pragma once

#include "Entry.h"

class SingleLineFile : public Entry {
private:
    std::string content;

public:
    SingleLineFile(const std::string& name);
    virtual ~SingleLineFile();

    virtual void cat() const override;
    virtual void edit() override;

    void setContent(const std::string& newContent);
};