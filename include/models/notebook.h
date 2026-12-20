#ifndef ASHEN_NOTEBOOK_H
#define ASHEN_NOTEBOOK_H

#include "models/enums.h"
#include <string>

struct NotebookEntry {
    std::string id;
    NotebookCategory category = NotebookCategory::CONFIRMED_FACT;
    std::string title;
    std::string detail;
    std::string source;
    bool unlocked = false;
};

struct PlayerNote {
    std::string id;
    std::string timeLabel;
    std::string text;
};

#endif
