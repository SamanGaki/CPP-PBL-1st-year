#ifndef ASHEN_DEDUCTION_H
#define ASHEN_DEDUCTION_H

#include <string>
#include <vector>

// A recorded suspect quote usable in Evidence Confrontation & Cross-Suspect Playback.
struct RecordedStatement {
    std::string id;
    std::string suspectId;
    std::string suspectName;
    std::string quote;
    std::string contextNote;
    bool recorded = false;
    bool confronted = false;
};

// Rule evaluated when the player presents (statementId + evidenceId) to targetSuspectId.
struct ConfrontationRule {
    std::string id;
    std::string targetSuspectId;
    std::string statementId;
    std::string evidenceId;

    // "correct", "insufficient", or "irrelevant"
    std::string outcome = "irrelevant";
    std::string reactionText;
    std::string newEmotion;
    std::string setsFlag;
    std::string grantsEvidenceId;
    std::string logsNotebookId;
    std::string unlocksLocationId;
};

// Selectable pin on the Red-String Deduction Board.
struct DeductionNode {
    std::string id;
    std::string label;
    std::string kind;   // "CLUE", "SUSPECT", "LOCATION", "STATEMENT"
    std::string refId;  // Evidence/Suspect/Location/Statement ID used to check unlock
    int xPercent = 20;
    int yPercent = 20;
};

// Valid pair on the Red-String Deduction Board.
struct DeductionRule {
    std::string id;
    std::string nodeA;
    std::string nodeB;
    std::string title;
    std::string insightText;
    int creditReward = 20;
    std::string setsFlag;
    std::string logsNotebookId;
    std::string unlocksLocationId;
};

// Recorded player connection on the Red-String Deduction Board.
struct DeductionConnection {
    std::string id;
    std::string nodeA;
    std::string nodeB;
    bool valid = false;
    std::string title;
    std::string summary;
    std::string timeLabel;
};

// Logged credit delta for transparent player feedback.
struct CreditTransaction {
    std::string id;
    std::string reason;
    int delta = 0;
    int balanceAfter = 0;
    std::string timeLabel;
};

#endif
