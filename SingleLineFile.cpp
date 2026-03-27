#include "SingleLineFile.h"

void SingleLineFile::edit(string imp) {
    if (content.empty()) {
        content.push_back(imp);
    }
    else {
        content[0] = imp;
    }
}
