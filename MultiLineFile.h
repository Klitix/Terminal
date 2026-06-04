#pragma once

#include <string>

#include "Entry.h"

struct MultiLineFile : public Entry {
	MultiLineFile(string name) : Entry(name) {}
	virtual void edit(string imp);
	virtual string displayContent();
};
