#pragma once

#include "entry.h"

namespace til {

struct UnknownTypeFile : Entry {

   UnknownTypeFile(const std::string& name);
    ~UnknownTypeFile() override;

    Entry* edit() override;
};
}  // namespace til