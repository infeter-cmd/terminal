// Terminal.h
#pragma once

#include "Directory.h"
#include "SingleLineFile.h"
#include "MultiLineFile.h"
#include "PostponedFile.h"
#include <vector>
#include <string>

class Terminal {
private:
    Directory* root;
    std::vector<Directory*> path;  // текущий путь, последний элемент — текущая директория

    void showHelp() const;
    void processCommand(const std::string& raw);
    bool parseSingleArg(const std::vector<std::string>& args, std::string& out);
    bool parseTwoArgs(const std::vector<std::string>& args, std::string& out1, std::string& out2);

public:
    Terminal();
    ~Terminal();

    void run();
};