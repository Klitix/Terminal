#include "Entry.h"

Entry::Entry(std::string name) {
    this->name = name;
    this->content = {};
}

string Entry::displayContent() {
    if (content.empty()) {
        return "File is empty";
    }

    string result;
    for (size_t i = 0; i < content.size(); ++i) {
        result += content[i];
        if (i + 1 < content.size()) {
            result += '\n';
        }
    }
    return result;
}

void Entry::hide() {
    if (!name.empty() && name[0] != '.' && !isHidden()) {
        name = '.' + name;
        hidden = true;
    }
}

void Entry::rename(string NewName) {
    name = NewName;
}

void Entry::unhide() {
    if (!name.empty() && name[0] == '.' && isHidden()) {
        name = name.substr(1);
        hidden = false;
    }
}

void Entry::edit(string imp) {
}
