#pragma once

#include "directory.h"
#include "entry.h"

namespace til {

class Terminal final {

    Directory* root;

    std::vector<Directory*> path;

    Directory* cwd() const;
    std::string prompt() const;

public:
    Terminal(Directory* root);

    void run();
};
}  // namespace til