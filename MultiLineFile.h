#pragma once

#include <string>

#include "Entry.h"

struct MultiLineFile : public Entry {
	MultiLineFile(std::string name) : Entry(name) {}
	virtual void edit(string imp);
	virtual string displayContent();
};
