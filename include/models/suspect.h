#ifndef ASHEN_SUSPECT_H
#define ASHEN_SUSPECT_H

#include <map>
#include <string>
#include <vector>

struct DialogueChoice {
    std::string id;
    std::string text;
    std::string nextNodeId;

    // Optional conditions checked by C++ DialogueManager
    std::string requiredEvidenceId;
    std::string requiredFlag;
    std::string setsFlag;
    bool onceOnly = false;
};

struct DialogueNode {
    std::string id;
    std::string speakerName;
    std::string emotion; // e.g., "Composed", "Guarded", "Rattled", "Defensive"
    std::string text;

    std::string grantsEvidenceId;
    std::string setsFlag;
    std::string recordsStatementId; // Stage 2: auto-records a quote into Confrontation log
    std::vector<std::string> logsNotebookIds;

    std::vector<DialogueChoice> choices;
};

struct SuspectProfile {
    std::string id;
    std::string name;
    std::string role;
    std::string relationToVictim;
    std::string bio;
    std::string portraitAsset;

    bool available = true;
    std::string unavailableReason;
    std::string currentLocationId;
    std::string currentEmotion = "Composed";
    bool interviewed = false;
    int trustLevel = 50;

    // Stage 2 clock schedule (optional override after a campus minute threshold)
    int moveAfterMinutes = 0;
    std::string moveToLocationId;
    int unavailableAfterMinutes = 0;
    std::string lateUnavailableReason;
    std::string lateTimeGreeting;

    std::string rootNodeId = "root";
    std::map<std::string, DialogueNode> nodes;
};

#endif
