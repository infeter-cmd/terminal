#include "single_line_file.h"
#include "entry.h"
#include <iostream>
#include <limits>

namespace til {

SingleLineFile::SingleLineFile(const std::string& name, const std::string& text)
    : Entry(name), content(text) {
    std::cout << "File '" << name << "' successfully created.\n";
}

SingleLineFile::~SingleLineFile() {
    std::cout << "File '" << entry_name << "' successfully deleted.\n";
}

void SingleLineFile::display() const {
    std::cout << content << "\n";
}

Entry* SingleLineFile::edit() {
    std::cout << "Old content: " << content << "\n";
    std::cout << "New content:\n";

    std::string NewContent;
    std::getline(std::cin, NewContent);
    setContent(NewContent);
    return this;
}

void SingleLineFile::setContent(const std::string& new_content) {
    content = new_content;
}
}  // namespace til