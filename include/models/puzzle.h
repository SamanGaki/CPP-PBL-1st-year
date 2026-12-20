#ifndef ASHEN_PUZZLE_H
#define ASHEN_PUZZLE_H

#include <string>
#include <vector>

// -----------------------------------------------------------------------------
// Simulated In-Game Desktop / Mini-OS (100% simulated inside C++ state)
// -----------------------------------------------------------------------------
struct DesktopEmail {
    std::string id;
    std::string sender;
    std::string subject;
    std::string timestamp;
    std::string body;
    bool read = false;
    std::string grantsEvidenceId;
    std::string logsNotebookId;
};

struct DesktopFolder {
    std::string id;
    std::string name;
    bool locked = true;
    std::string passwordHint;
    std::string expectedPassword;
    std::string contentsSummary;
    std::string grantsEvidenceId;
    std::string logsNotebookId;
};

struct DesktopDeletedFile {
    std::string id;
    std::string filename;
    std::string sizeLabel;
    std::string sectorHint;
    std::string expectedRecoveryCode;
    bool recovered = false;
    std::string recoveredContent;
    std::string grantsEvidenceId;
    std::string logsNotebookId;
};

struct DesktopActivityEntry {
    std::string timestamp;
    std::string actor;
    std::string action;
};

struct DesktopState {
    bool openedOnce = false;
    std::vector<DesktopEmail> emails;
    DesktopFolder lockedFolder;
    DesktopDeletedFile deletedFile;
    std::vector<DesktopActivityEntry> activityLog;
    bool telemetryScreenOpen = false;
    long long telemetryOpenedEpoch = 0;
    std::string lastStatus;
};

// -----------------------------------------------------------------------------
// Forensic Mini-Puzzles with Countdown Timers & Manual Hints
// -----------------------------------------------------------------------------
struct ForensicPuzzle {
    std::string id;
    std::string title;
    std::string type; // "CCTV_CONTRAST" | "TORN_DOCUMENT" | "RELAY_CIPHER"
    std::string prompt;
    std::string hintText;

    int timeLimitSeconds = 45;
    bool started = false;
    long long startEpochSeconds = 0;
    bool solved = false;
    bool solvedInTime = false;
    bool hintUsed = false;

    // Validation targets
    int targetBrightness = 0;
    int targetContrast = 0;
    int tolerance = 12;
    std::vector<std::string> fragments;
    std::string expectedAnswer; // Order string e.g. "2,0,3,1" or cipher code

    std::string successText;
    std::string grantsEvidenceId;
    std::string logsNotebookId;
};

// -----------------------------------------------------------------------------
// Final Accusation, 500-Point Scoring & Endings
// -----------------------------------------------------------------------------
struct ScoreBreakdown {
    int clueScore = 0;            // /100
    int evidenceAccuracy = 0;     // /100
    int interrogationScore = 0;   // /100
    int puzzleScore = 0;          // /100
    int timeScore = 0;            // /100
    int totalScore = 0;           // /500
    std::string rankLetter = "D"; // S, A, B, C, D
    std::string rankTitle = "Wrong Conclusion";
};

struct EndingReport {
    bool completed = false;
    std::string endingId;    // ENDING_S, ENDING_A, ENDING_B, ENDING_C, ENDING_SECRET
    std::string title;
    std::string subtitle;
    std::string epilogue;
    std::string accusedSuspectId;
    std::string accusedMotiveId;
    std::string timelineChoiceId;
    ScoreBreakdown score;
};

#endif
