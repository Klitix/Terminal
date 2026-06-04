#include <iostream>
#include <string>
#include "Terminal.h"
#include "MultiLineFile.h"
#include "SingleLineFile.h"

Terminal::Terminal() {
    root = new Directory("root");
    cwd = root;
}

void Terminal::run() {
    string line;

    while (true) {
        string pathhh = "";
        for (Directory* dir : path) {
            pathhh += dir->getname() + "/";
        }
        pathhh += cwd->getname();

        cout << pathhh << "> ";

        if (!getline(cin, line)) {
            break;
        }

        if (line == "exit") {
            break;
        }

        if (line == "ls") {
            ls();
            continue;
        }

        if (line == "help") {
            help();
            continue;
        }

        if (line.rfind("rm ", 0) == 0) {
            rm(line.substr(3));
            continue;
        }

        if (line.rfind("restore ", 0) == 0) {
            restore(line.substr(8));
            continue;
        }

        if (line.rfind("mkdir ", 0) == 0) {
            string name = line.substr(6);
            if(name[0] == '.') {
                cout << "Forbidden name" << endl;
                continue;
            }
            mkdir(name);
            continue;
        }

        if (line.rfind("touch ", 0) == 0) {
            string name = line.substr(6);
            if(name[0] == '.') {
                cout << "Forbidden name" << endl;
                continue;
            }
            touch(line.substr(6));
            continue;
        }

        if (line.rfind("cd ", 0) == 0) {
            cd(line.substr(3));
            continue;
        }

        if (line.rfind("edit ", 0) == 0) {
            edit(line.substr(5));
            continue;
        }

        if (line.rfind("cat ", 0) == 0) {
            cat(line.substr(4));
            continue;
        }

        if (line.rfind("mv ", 0) == 0) {
            string args = line.substr(3);

            size_t spacePos = args.find(' ');
            if (spacePos == string::npos) {
                string tm = "Use: mv <source> <destination>";
                std::cout << tm << std::endl;
                continue;
            }

            string from = args.substr(0, spacePos);
            string to = args.substr(spacePos + 1);

            mv(from, to);
            continue;
        }


        cout << "Unknown command" << endl;
    }
}

void Terminal::cd(string nameDir) {
    if (nameDir == "..") {
        if (path.empty()) {
            cout << "Already at root" << endl;
            return;
        }

        cwd = path.back();
        path.pop_back();
        return;
    }

    for (Entry* e : cwd->getChildren()) {
        if (e != nullptr 
            && e->getname() == nameDir
        ) {
            Directory* dir = e->asDirectory();
            if (dir != nullptr 
                && dir -> asDirectory()
            ) {
                path.push_back(cwd);
                cwd = dir;
                return;
            }

            cout << nameDir << " is not a directory" << endl;
            return;
        }
    }
    cout << "No such directory: " << nameDir << endl;
}

void Terminal::ls() {
    cout << "Visible:" << endl;
    for (Entry* e : cwd->getChildren()) {
        if (e != nullptr 
            && !e -> isHidden() 
            && e->asDirectory()
        ) {
            cout << e->displayName() << endl;
        }
    }
    cout << "Unvisible:" << endl;
    for (Entry* e : cwd->getChildren()) {
        if (e != nullptr 
            && e -> isHidden() 
            && e->asDirectory()
        ) {
            cout << e->displayName() << endl;
        }
    }
    cout << "Files Visible:" << endl;
    for (Entry* e : cwd->getChildren()) {
        if (e != nullptr 
            && !e->isHidden()
            && !e->asDirectory())
        {
            cout << e->displayName() << endl;
        }
    }

    cout << "Files !Visible:" << endl;
    for (Entry* e : cwd->getChildren()) {
        if (e != nullptr 
            && e->isHidden()
            && !e->asDirectory()
        ) {
            cout << e->displayName() << endl;
        }
    }
}

void Terminal::mkdir(string name) {
    Directory* newDir = new Directory(name);
    cwd->addChild(newDir);
    cout << "Created directory: " << name << endl;
}

void Terminal::touch(string name) {
    string imp;

    cout << "1 or 2 (Single or Multiline)" << endl;
    if (!getline(cin, imp)) {
        return;
    }

    if (imp == "1") {
        Entry* newFile = new SingleLineFile(name);
        cwd->addChild(newFile);
        cout << "Created SingleLine file: " << name << endl;
        return;
    }

    if (imp == "2") {
        Entry* newFile = new MultiLineFile(name);
        cwd->addChild(newFile);
        cout << "Created MultiLine file: " << name << endl;
        return;
    }

    cout << "Unknown file type" << endl;
}

void Terminal::help() {
    cout << "cd - perehod v directory " << endl;
    cout << "ls - list dir and files" << endl;
    cout << "mkdir - create new dir " << endl;
    cout << "exit - exit " << endl;
    cout << "touch - create file " << endl;
    cout << "rm - delete file/directory " << endl;
    cout << "mv - remove file/directory " << endl;
    cout << "restore - restore file/directory " << endl;
    cout << "cat - Display file content " << endl;
    cout << "edit - edit file content(. - stop)" << endl;
}

void Terminal::rm(string nameDir) {
    for (Entry* e : cwd->getChildren()) {
        if (e->getname() == nameDir 
            && !e->isHidden()
        ) {
            e->hide();
            cout << "Removed: " << nameDir << endl;
            return;
        }
    }
    cout << "No such file or directory: " << nameDir << endl;
}

void Terminal::restore(string nameDir) {
    for (Entry* e : cwd->getChildren()) {
        string name = e->getname();
        if (name.substr(1) == nameDir 
            && e->isHidden()
        ) {
            e->unhide();
            cout << "Restored: " << nameDir << endl;
            return;
        }
    }
    cout << "No such file or directory: " << nameDir << endl;
}

void Terminal::cat(string nameFile) {
    for (Entry* e : cwd->getChildren()) {
        if (e->getname() == nameFile 
            && !e->isHidden() 
            && !e->asDirectory()
        ) {
            cout << e->displayContent() << endl;
            return;
        }
    }
    cout << "No such file: " << nameFile << endl;
}


void Terminal::mv(string oldObj, string newName) {
    for (Entry* e : cwd->getChildren()) {
        if (e->getname() == oldObj 
            && !e->isHidden()
        ) {
            e->rename(newName);
            cout << "Succesfully renamed to " << newName << endl;
            return;
        }
    }
    cout << "No such file/directory" << endl;
}

void Terminal::edit(string nameFile) {
    for (Entry* e : cwd->getChildren()) {
        if (e->getname() == nameFile 
            && !e->isHidden() 
            && !e->asDirectory()
        ) {
            if (e->issingle()) {
                string imp;
                if (!getline(cin, imp)) {
                    return;
                }

                e->edit(imp);
                return;
            }
            cout << "Enter text line by line, . - finish" << endl;

            string imp;
            while (getline(cin, imp)) {
                if (imp == ".") {
                    return;
                }

                e->edit(imp);
            }

            return;
        }
    }
    cout << "No such file" << endl;
}
