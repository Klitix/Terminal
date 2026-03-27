#include "MultiLineFile.h"
#include <iostream>

void MultiLineFile::edit(string imp) {
	content.push_back(imp);
}

string MultiLineFile::displayContent() {
    if (content.empty()) {
        return "File is empty";
    }

    string result;
    for (size_t i = 0; i < content.size(); ++i) {
        result += content[i];
        if (i + 1 < content.size()) {
            result += '\n';
        }
    }

    return result;
}
