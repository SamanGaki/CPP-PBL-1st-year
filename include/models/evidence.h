#ifndef ASHEN_EVIDENCE_H
#define ASHEN_EVIDENCE_H

#include "models/enums.h"
#include <map>
#include <string>
#include <vector>

struct EvidenceItem {
    std::string id;
    std::string name;
    std::string categoryLabel; // e.g., "Physical", "Digital", "Document"
    EvidenceQuality quality = EvidenceQuality::KEY;
    std::string shortSummary;
    std::string detailedInspection;
    std::string foundAtLocationId;
    std::string foundTimeLabel;

    bool discovered = false;
    bool markedImportant = false;

    // Pairs with another evidence ID -> deduction/comparison note revealed by C++.
    std::map<std::string, std::string> comparisonInsights;
    // Optional notebook entry logged when two specific clues are compared.
    std::map<std::string, std::string> comparisonNotebookLogs;
};

#endif
