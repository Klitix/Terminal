#pragma once

#include "Entry.h"

struct SingleLineFile : public Entry {
	SingleLineFile(std::string name) : Entry(name) {}

	virtual bool issingle() { return true; };
	virtual void edit(string imp);

	std::string displayContent() override {
		if (content.empty()) {
			return "File is empty";
		}

		return content[0];
	}
};