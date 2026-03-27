#include "Directory.h"

Directory::Directory(std::string name) {
    this->name = name;
}

std::string Directory::displayName() {
    return name + "/";
}

void Directory::addChild(Entry* e) {
    children.push_back(e);
}

std::vector<Entry*>& Directory::getChildren() {
    return children;
}

Directory::~Directory() {
    for (Entry* e : children) {
        delete e;
    }
}

