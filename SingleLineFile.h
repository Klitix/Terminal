#pragma once

#include "Entry.h"

struct SingleLineFile : public Entry {
	SingleLineFile(string name) : Entry(name) {}

	virtual bool issingle() { return true; };
	virtual void edit(string imp);

	string displayContent() override {
		if (content.empty()) {
			return "File is empty";
		}

		return content[0];
	}
};