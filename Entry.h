#pragma once

#include <string>
#include <vector>

using namespace std;

struct Directory;

struct Entry {
    Entry(string name);
    Entry() : name(""), hidden(false), content({}) {}

    virtual bool issingle() { return false; }
    virtual void edit(string imp);
    virtual void rename(string NewName);
    virtual string displayContent();
    virtual bool isHidden() { return hidden; }
    virtual Directory* asDirectory() { return nullptr; }
    virtual string getname() { return name; }
    virtual string displayName() { return name; }
    virtual void hide();
    virtual void unhide();
    virtual ~Entry() = default;

    string name;
    bool hidden = false;
    vector<string> content;
};
