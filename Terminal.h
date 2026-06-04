#pragma once
#include "Directory.h"
#include <string>
#include <vector>

struct Terminal {
	Terminal();

	Directory* root;
	Directory* cwd;
	std::vector<Directory*> path;

	virtual void run();
	virtual void cd(string nameDir);
	virtual void rm(string name);
	virtual void restore(string name);
	virtual void cat(string nameFile);
	virtual void mkdir(string createDir);
	virtual void mv(string oldObj, string newObj);
	virtual void touch(string createFile);
	virtual void edit(string File);
	virtual void ls();
	virtual void help();
};
