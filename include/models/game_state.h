#ifndef ASHEN_GAME_STATE_H
#define ASHEN_GAME_STATE_H

#include "models/deduction.h"
#include "models/enums.h"
#include "models/evidence.h"
#include "models/location.h"
#include "models/notebook.h"
#include "models/puzzle.h"
#include "models/suspect.h"
#include <map>
#include <string>
#include <vector>

struct AudioSettings {
    int masterVolume = 80;
    int musicVolume = 60;
    int sfxVolume = 85;
    bool muted = false;
};

struct IntroBeat {
    std::string timeLabel;
    std::string title;
    std::string narration;
};

struct CaseBriefing {
    std::string caseTitle;
    std::string campusName;
    std::string victimName;
    std::string victimRole;
    std::string incidentContext;
    std::string objective;
    std::vector<std::string> initialSuspects;
    std::vector<std::string> initialTimeline;
};

struct GameState {
    int stageVersion = 2;
    GamePhase phase = GamePhase::MAIN_MENU;
    int introStep = 0;

    std::string currentLocationId = "lab_302";
    std::string activeSuspectId;
    std::string activeDialogueNodeId;

    // Campus clock in minutes from midnight (1425 = 11:45 PM)
    int campusTimeMinutes = 1425;
    int credits = 100;

    std::map<std::string, bool> flags;
    std::map<std::string, bool> usedDialogueChoices;
    std::map<std::string, bool> usedConfrontations; // key: suspectId|statementId|evidenceId

    std::vector<RoomLocation> locations;
    std::vector<SuspectProfile> suspects;
    std::vector<EvidenceItem> evidence;
    std::vector<NotebookEntry> notebookEntries;
    std::vector<PlayerNote> playerNotes;

    // Stage 2 collections
    std::vector<RecordedStatement> recordedStatements;
    std::vector<ConfrontationRule> confrontationRules;
    std::vector<DeductionNode> deductionNodes;
    std::vector<DeductionRule> deductionRules;
    std::vector<DeductionConnection> deductionConnections;
    std::vector<CreditTransaction> creditLog;

    // Stage 3 systems: Simulated Desktop, Forensic Puzzles, Framing Twist & Ending
    DesktopState desktop;
    std::vector<ForensicPuzzle> puzzles;
    bool twistTriggered = false;
    bool playerFramed = false;
    bool playerCleared = false;
    int correctConfrontationsCount = 0;
    EndingReport ending;

    std::vector<IntroBeat> introBeats;
    CaseBriefing briefing;
    AudioSettings settings;

    std::string lastFeedback;
    std::string lastComparisonResult;
    bool comparisonSuccess = false;
    std::string lastConfrontationOutcome; // correct | insufficient | irrelevant | already_used
    std::string lastConfrontationText;
    std::string lastCreditToast;
};

#endif
