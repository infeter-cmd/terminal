// PostponedFile.h
#pragma once

#include "Entry.h"

class PostponedFile : public Entry {
private:
    std::string buffer;

public:
    PostponedFile(const std::string& name);
    virtual ~PostponedFile();

    virtual void cat() const override;
    virtual void edit() override;  // здесь определяется тип
};