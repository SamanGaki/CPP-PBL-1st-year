#ifndef ASHEN_GAME_ENGINE_H
#define ASHEN_GAME_ENGINE_H

#include "models/game_state.h"
#include "utils/json.h"
#include <string>

// Central C++ game engine holding authoritative GameState and returning JSON snapshots.
class GameEngine {
public:
    explicit GameEngine(const std::string& baseDir);

    // State lifecycle actions
    void startNewGame();
    bool advanceIntro();
    void skipIntroToBriefing();
    void startExploration();
    void setPaused(bool paused);
    void returnToMainMenu();

    // Exploration, Suspects, Evidence, Notebook
    bool enterLocation(const std::string& locationId, std::string& outMsg);
    bool inspectHotspot(const std::string& hotspotId, std::string& outMsg);
    bool startDialogue(const std::string& suspectId, std::string& outMsg);
    bool chooseDialogueOption(const std::string& choiceId, std::string& outMsg);
    void closeDialogue();

    bool toggleEvidenceImportant(const std::string& evidenceId, std::string& outMsg);
    bool compareEvidence(const std::string& idA, const std::string& idB, std::string& outMsg);

    bool addPlayerNote(const std::string& text, std::string& outMsg);
    bool deletePlayerNote(const std::string& noteId, std::string& outMsg);

    // Stage 2: Confrontation, Red-String Deduction Board, and Campus Clock
    bool presentConfrontation(const std::string& targetSuspectId,
                              const std::string& statementId,
                              const std::string& evidenceId,
                              std::string& outMsg);
    bool connectDeductionNodes(const std::string& nodeA,
                               const std::string& nodeB,
                               std::string& outMsg);
    bool advanceClock(int minutes, std::string& outMsg);

    // Stage 3: Simulated Desktop, Forensic Puzzles, Twist Clearance & Final Accusation
    bool openDesktop(std::string& outMsg);
    bool readDesktopEmail(const std::string& emailId, std::string& outMsg);
    bool unlockDesktopFolder(const std::string& password, std::string& outMsg);
    bool recoverDesktopFile(const std::string& recoveryCode, std::string& outMsg);
    bool setTelemetryScreen(bool open, std::string& outMsg);
    bool pollTelemetrySecret(bool& outTriggered, int& outRemainingSeconds);

    bool startPuzzle(const std::string& puzzleId, std::string& outMsg);
    bool requestPuzzleHint(const std::string& puzzleId, std::string& outMsg);
    bool submitPuzzle(const std::string& puzzleId,
                      int brightness,
                      int contrast,
                      const std::string& answer,
                      std::string& outMsg);

    bool clearPlayerName(const std::vector<std::string>& evidenceIds, std::string& outMsg);
    bool submitAccusation(const std::string& culpritId,
                          const std::string& motiveId,
                          const std::vector<std::string>& evidenceIds,
                          const std::string& timelineChoiceId,
                          std::string& outMsg);

    // Save / Load / Settings
    bool saveToSlot(int slot, std::string& outMsg);
    bool loadFromSlot(int slot, std::string& outMsg);
    JsonValue getSaveSlotsJson() const;
    void updateSettings(int masterVol, int musicVol, int sfxVol, bool muted);

    // Serialize entire public state for frontend rendering
    JsonValue toStateJson() const;

    bool shouldExit() const { return exitRequested_; }
    void requestExit() { exitRequested_ = true; }

private:
    std::string baseDir_;
    GameState state_;
    GamePhase phaseBeforePause_ = GamePhase::EXPLORING;
    bool exitRequested_ = false;
};

#endif
