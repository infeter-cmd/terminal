#pragma once

#include "directory.h"
#include "entry.h"

namespace til {

struct Terminal {

    Directory* root;

    std::vector<Directory*> path;

    Terminal(Directory* root);

    Directory* cwd() const;
    std::string prompt() const;
    void run();
};
}  // namespace til