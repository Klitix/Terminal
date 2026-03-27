#pragma once
#include "Entry.h"
#include <vector>
#include <string>

struct Directory : public Entry {
    std::vector<Entry*> children;

    Directory(std::string name);

    std::string displayName() override;
    Directory* asDirectory() override { return this; }

    void addChild(Entry* e);
    std::vector<Entry*>& getChildren();
    ~Directory();
};
