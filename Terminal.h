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
	virtual void cd(std::string nameDir);
	virtual void rm(std::string name);
	virtual void restore(std::string name);
	virtual void cat(std::string nameFile);
	virtual void mkdir(std::string createDir);
	virtual void mv(std::string oldObj, std::string newObj);
	virtual void touch(std::string createFile);
	virtual void edit(string File);
	virtual void ls();
	virtual void help();
};
