#include "engine/game_engine.h"
#include "data/case_data.h"
#include "engine/confrontation_manager.h"
#include "engine/deduction_manager.h"
#include "engine/dialogue_manager.h"
#include "engine/ending_manager.h"
#include "engine/evidence_manager.h"
#include "engine/exploration_manager.h"
#include "engine/notebook_manager.h"
#include "engine/twist_manager.h"
#include "systems/clock_manager.h"
#include "systems/desktop_manager.h"
#include "systems/puzzle_manager.h"
#include "systems/save_manager.h"
#include "utils/string_utils.h"

#include <algorithm>

GameEngine::GameEngine(const std::string& baseDir) : baseDir_(baseDir) {
    SaveManager::loadSettings(state_.settings, baseDir_);
    CaseData::initializeNewCase(state_);
    state_.phase = GamePhase::MAIN_MENU;
    state_.lastFeedback = "Ready.";
}

void GameEngine::startNewGame() {
    CaseData::initializeNewCase(state_);
    state_.phase = GamePhase::INTRO;
    state_.introStep = 0;
}

bool GameEngine::advanceIntro() {
    if (state_.phase != GamePhase::INTRO) {
        return false;
    }
    if (state_.introStep + 1 < static_cast<int>(state_.introBeats.size())) {
        state_.introStep++;
    } else {
        state_.phase = GamePhase::BRIEFING;
    }
    return true;
}

void GameEngine::skipIntroToBriefing() {
    if (state_.phase == GamePhase::INTRO) {
        state_.phase = GamePhase::BRIEFING;
    }
}

void GameEngine::startExploration() {
    state_.phase = GamePhase::EXPLORING;
    state_.lastFeedback = "You are inside Neuro-Signals Lab 302. Click objects to examine them or talk to suspects.";
}

void GameEngine::setPaused(bool paused) {
    if (paused && state_.phase != GamePhase::PAUSED && state_.phase != GamePhase::MAIN_MENU) {
        phaseBeforePause_ = state_.phase;
        state_.phase = GamePhase::PAUSED;
    } else if (!paused && state_.phase == GamePhase::PAUSED) {
        state_.phase = phaseBeforePause_;
    }
}

void GameEngine::returnToMainMenu() {
    state_.phase = GamePhase::MAIN_MENU;
}

bool GameEngine::enterLocation(const std::string& locationId, std::string& outMsg) {
    return ExplorationManager::enterLocation(state_, locationId, outMsg);
}

bool GameEngine::inspectHotspot(const std::string& hotspotId, std::string& outMsg) {
    return ExplorationManager::inspectHotspot(state_, hotspotId, outMsg);
}

bool GameEngine::startDialogue(const std::string& suspectId, std::string& outMsg) {
    return DialogueManager::startDialogue(state_, suspectId, outMsg);
}

bool GameEngine::chooseDialogueOption(const std::string& choiceId, std::string& outMsg) {
    return DialogueManager::chooseOption(state_, choiceId, outMsg);
}

void GameEngine::closeDialogue() {
    DialogueManager::closeDialogue(state_);
}

bool GameEngine::toggleEvidenceImportant(const std::string& evidenceId, std::string& outMsg) {
    bool ok = EvidenceManager::toggleImportant(state_, evidenceId, outMsg);
    state_.lastFeedback = outMsg;
    return ok;
}

bool GameEngine::compareEvidence(const std::string& idA, const std::string& idB, std::string& outMsg) {
    bool ok = EvidenceManager::compareEvidence(state_, idA, idB, outMsg);
    state_.lastFeedback = outMsg;
    return ok;
}

bool GameEngine::addPlayerNote(const std::string& text, std::string& outMsg) {
    bool ok = NotebookManager::addCustomNote(state_, text, outMsg);
    state_.lastFeedback = outMsg;
    return ok;
}

bool GameEngine::deletePlayerNote(const std::string& noteId, std::string& outMsg) {
    bool ok = NotebookManager::deleteCustomNote(state_, noteId, outMsg);
    state_.lastFeedback = outMsg;
    return ok;
}

bool GameEngine::presentConfrontation(const std::string& targetSuspectId,
                                      const std::string& statementId,
                                      const std::string& evidenceId,
                                      std::string& outMsg) {
    return ConfrontationManager::presentConfrontation(
        state_, targetSuspectId, statementId, evidenceId, outMsg);
}

bool GameEngine::connectDeductionNodes(const std::string& nodeA,
                                       const std::string& nodeB,
                                       std::string& outMsg) {
    return DeductionManager::connectNodes(state_, nodeA, nodeB, outMsg);
}

bool GameEngine::advanceClock(int minutes, std::string& outMsg) {
    int safeMins = std::clamp(minutes, 1, 60);
    auto unlocked = ClockManager::advanceTime(state_, safeMins);
    outMsg = "Campus clock advanced to " + strutil::formatClockMinutes(state_.campusTimeMinutes) + ".";
    if (!unlocked.empty()) {
        outMsg += " [New Wing Unlocked: " + unlocked[0] + "]";
    }
    state_.lastFeedback = outMsg;
    return true;
}

bool GameEngine::openDesktop(std::string& outMsg) {
    return DesktopManager::openDesktop(state_, outMsg);
}

bool GameEngine::readDesktopEmail(const std::string& emailId, std::string& outMsg) {
    return DesktopManager::readEmail(state_, emailId, outMsg);
}

bool GameEngine::unlockDesktopFolder(const std::string& password, std::string& outMsg) {
    return DesktopManager::unlockFolder(state_, password, outMsg);
}

bool GameEngine::recoverDesktopFile(const std::string& recoveryCode, std::string& outMsg) {
    return DesktopManager::recoverDeletedFile(state_, recoveryCode, outMsg);
}

bool GameEngine::setTelemetryScreen(bool open, std::string& outMsg) {
    return DesktopManager::setTelemetryScreen(state_, open, outMsg);
}

bool GameEngine::pollTelemetrySecret(bool& outTriggered, int& outRemainingSeconds) {
    return DesktopManager::pollTelemetrySecret(state_, outTriggered, outRemainingSeconds);
}

bool GameEngine::startPuzzle(const std::string& puzzleId, std::string& outMsg) {
    return PuzzleManager::startPuzzle(state_, puzzleId, outMsg);
}

bool GameEngine::requestPuzzleHint(const std::string& puzzleId, std::string& outMsg) {
    return PuzzleManager::requestHint(state_, puzzleId, outMsg);
}

bool GameEngine::submitPuzzle(const std::string& puzzleId,
                              int brightness,
                              int contrast,
                              const std::string& answer,
                              std::string& outMsg) {
    return PuzzleManager::submitPuzzle(state_, puzzleId, brightness, contrast, answer, outMsg);
}

bool GameEngine::clearPlayerName(const std::vector<std::string>& evidenceIds, std::string& outMsg) {
    return TwistManager::clearPlayerName(state_, evidenceIds, outMsg);
}

bool GameEngine::submitAccusation(const std::string& culpritId,
                                  const std::string& motiveId,
                                  const std::vector<std::string>& evidenceIds,
                                  const std::string& timelineChoiceId,
                                  std::string& outMsg) {
    return EndingManager::submitAccusation(
        state_, culpritId, motiveId, evidenceIds, timelineChoiceId, outMsg);
}

bool GameEngine::saveToSlot(int slot, std::string& outMsg) {
    bool ok = SaveManager::saveGame(state_, slot, baseDir_, outMsg);
    state_.lastFeedback = outMsg;
    return ok;
}

bool GameEngine::loadFromSlot(int slot, std::string& outMsg) {
    return SaveManager::loadGame(state_, slot, baseDir_, outMsg);
}

JsonValue GameEngine::getSaveSlotsJson() const {
    return SaveManager::listSaveSlots(baseDir_);
}

void GameEngine::updateSettings(int masterVol, int musicVol, int sfxVol, bool muted) {
    state_.settings.masterVolume = std::clamp(masterVol, 0, 100);
    state_.settings.musicVolume = std::clamp(musicVol, 0, 100);
    state_.settings.sfxVolume = std::clamp(sfxVol, 0, 100);
    state_.settings.muted = muted;
    SaveManager::saveSettings(state_.settings, baseDir_);
}

JsonValue GameEngine::toStateJson() const {
    JsonValue root = JsonValue::makeObject();
    root.set("stageVersion", JsonValue::makeInt(state_.stageVersion));
    root.set("phase", JsonValue::makeString(gamePhaseToString(state_.phase)));
    root.set("introStep", JsonValue::makeInt(state_.introStep));
    root.set("currentLocationId", JsonValue::makeString(state_.currentLocationId));
    root.set("activeSuspectId", JsonValue::makeString(state_.activeSuspectId));
    root.set("activeDialogueNodeId", JsonValue::makeString(state_.activeDialogueNodeId));
    root.set("campusTimeMinutes", JsonValue::makeInt(state_.campusTimeMinutes));
    root.set("clockLabel", JsonValue::makeString(strutil::formatClockMinutes(state_.campusTimeMinutes)));
    root.set("credits", JsonValue::makeInt(state_.credits));
    root.set("lastFeedback", JsonValue::makeString(state_.lastFeedback));
    root.set("lastComparisonResult", JsonValue::makeString(state_.lastComparisonResult));
    root.set("comparisonSuccess", JsonValue::makeBool(state_.comparisonSuccess));
    root.set("lastConfrontationOutcome", JsonValue::makeString(state_.lastConfrontationOutcome));
    root.set("lastConfrontationText", JsonValue::makeString(state_.lastConfrontationText));
    root.set("lastCreditToast", JsonValue::makeString(state_.lastCreditToast));

    // Audio settings
    JsonValue settingsObj = JsonValue::makeObject();
    settingsObj.set("masterVolume", JsonValue::makeInt(state_.settings.masterVolume));
    settingsObj.set("musicVolume", JsonValue::makeInt(state_.settings.musicVolume));
    settingsObj.set("sfxVolume", JsonValue::makeInt(state_.settings.sfxVolume));
    settingsObj.set("muted", JsonValue::makeBool(state_.settings.muted));
    root.set("settings", settingsObj);

    // Intro beats
    JsonValue introArr = JsonValue::makeArray();
    for (const auto& beat : state_.introBeats) {
        JsonValue b = JsonValue::makeObject();
        b.set("timeLabel", JsonValue::makeString(beat.timeLabel));
        b.set("title", JsonValue::makeString(beat.title));
        b.set("narration", JsonValue::makeString(beat.narration));
        introArr.pushBack(b);
    }
    root.set("introBeats", introArr);

    // Case Briefing
    JsonValue br = JsonValue::makeObject();
    br.set("caseTitle", JsonValue::makeString(state_.briefing.caseTitle));
    br.set("campusName", JsonValue::makeString(state_.briefing.campusName));
    br.set("victimName", JsonValue::makeString(state_.briefing.victimName));
    br.set("victimRole", JsonValue::makeString(state_.briefing.victimRole));
    br.set("incidentContext", JsonValue::makeString(state_.briefing.incidentContext));
    br.set("objective", JsonValue::makeString(state_.briefing.objective));

    JsonValue initSusp = JsonValue::makeArray();
    for (const auto& s : state_.briefing.initialSuspects) {
        initSusp.pushBack(JsonValue::makeString(s));
    }
    br.set("initialSuspects", initSusp);

    JsonValue initTl = JsonValue::makeArray();
    for (const auto& t : state_.briefing.initialTimeline) {
        initTl.pushBack(JsonValue::makeString(t));
    }
    br.set("initialTimeline", initTl);
    root.set("briefing", br);

    // Locations & hotspots
    JsonValue locsArr = JsonValue::makeArray();
    for (const auto& loc : state_.locations) {
        JsonValue l = JsonValue::makeObject();
        l.set("id", JsonValue::makeString(loc.id));
        l.set("name", JsonValue::makeString(loc.name));
        l.set("subtitle", JsonValue::makeString(loc.subtitle));
        l.set("description", JsonValue::makeString(loc.description));
        l.set("svgAsset", JsonValue::makeString(loc.svgAsset));
        l.set("mapXPercent", JsonValue::makeInt(loc.mapXPercent));
        l.set("mapYPercent", JsonValue::makeInt(loc.mapYPercent));
        l.set("unlocked", JsonValue::makeBool(loc.unlocked));
        l.set("stagePreviewOnly", JsonValue::makeBool(loc.stagePreviewOnly));
        l.set("lockReason", JsonValue::makeString(loc.lockReason));
        l.set("visited", JsonValue::makeBool(loc.visited));

        JsonValue hsArr = JsonValue::makeArray();
        for (const auto& hs : loc.hotspots) {
            if (!ClockManager::isHotspotActive(state_, hs)) {
                continue;
            }
            JsonValue h = JsonValue::makeObject();
            h.set("id", JsonValue::makeString(hs.id));
            h.set("name", JsonValue::makeString(hs.name));
            h.set("xPercent", JsonValue::makeInt(hs.xPercent));
            h.set("yPercent", JsonValue::makeInt(hs.yPercent));
            h.set("widthPercent", JsonValue::makeInt(hs.widthPercent));
            h.set("heightPercent", JsonValue::makeInt(hs.heightPercent));
            h.set("type", JsonValue::makeString(hotspotTypeToString(hs.type)));
            h.set("hoverHint", JsonValue::makeString(hs.hoverHint));
            h.set("inspected", JsonValue::makeBool(hs.inspected));
            bool flagLocked = (!hs.requiresFlag.empty() &&
                               state_.flags.find(hs.requiresFlag) == state_.flags.end());
            bool evLocked = (!hs.requiresEvidenceId.empty() &&
                             !EvidenceManager::hasEvidence(state_, hs.requiresEvidenceId));
            h.set("locked", JsonValue::makeBool(flagLocked || evLocked));
            hsArr.pushBack(h);
        }
        l.set("hotspots", hsArr);
        locsArr.pushBack(l);
    }
    root.set("locations", locsArr);

    // Suspects + active dialogue node if talking
    JsonValue suspArr = JsonValue::makeArray();
    for (const auto& s : state_.suspects) {
        JsonValue sj = JsonValue::makeObject();
        sj.set("id", JsonValue::makeString(s.id));
        sj.set("name", JsonValue::makeString(s.name));
        sj.set("role", JsonValue::makeString(s.role));
        sj.set("relationToVictim", JsonValue::makeString(s.relationToVictim));
        sj.set("bio", JsonValue::makeString(s.bio));
        sj.set("portraitAsset", JsonValue::makeString(s.portraitAsset));
        sj.set("available", JsonValue::makeBool(s.available));
        sj.set("unavailableReason", JsonValue::makeString(s.unavailableReason));
        sj.set("currentLocationId", JsonValue::makeString(s.currentLocationId));
        sj.set("currentEmotion", JsonValue::makeString(s.currentEmotion));
        sj.set("interviewed", JsonValue::makeBool(s.interviewed));
        suspArr.pushBack(sj);
    }
    root.set("suspects", suspArr);

    // Active dialogue snapshot
    if (!state_.activeSuspectId.empty() && !state_.activeDialogueNodeId.empty()) {
        for (const auto& s : state_.suspects) {
            if (s.id == state_.activeSuspectId) {
                auto nodeIt = s.nodes.find(state_.activeDialogueNodeId);
                if (nodeIt != s.nodes.end()) {
                    JsonValue dlg = JsonValue::makeObject();
                    dlg.set("suspectId", JsonValue::makeString(s.id));
                    dlg.set("speakerName", JsonValue::makeString(nodeIt->second.speakerName));
                    dlg.set("emotion", JsonValue::makeString(nodeIt->second.emotion));
                    dlg.set("text", JsonValue::makeString(nodeIt->second.text));
                    dlg.set("portraitAsset", JsonValue::makeString(s.portraitAsset));

                    JsonValue chArr = JsonValue::makeArray();
                    auto visibleChoices = DialogueManager::getAvailableChoices(state_, nodeIt->second);
                    for (const auto& c : visibleChoices) {
                        JsonValue cj = JsonValue::makeObject();
                        cj.set("id", JsonValue::makeString(c.id));
                        cj.set("text", JsonValue::makeString(c.text));
                        cj.set("requiresEvidence", JsonValue::makeBool(!c.requiredEvidenceId.empty()));
                        chArr.pushBack(cj);
                    }
                    dlg.set("choices", chArr);
                    root.set("activeDialogue", dlg);
                }
                break;
            }
        }
    }

    // Discovered evidence only (undiscovered clues stay hidden in C++!)
    JsonValue evArr = JsonValue::makeArray();
    int totalEvidence = static_cast<int>(state_.evidence.size());
    int discoveredCount = 0;
    for (const auto& ev : state_.evidence) {
        if (!ev.discovered) continue;
        discoveredCount++;
        JsonValue ej = JsonValue::makeObject();
        ej.set("id", JsonValue::makeString(ev.id));
        ej.set("name", JsonValue::makeString(ev.name));
        ej.set("categoryLabel", JsonValue::makeString(ev.categoryLabel));
        ej.set("quality", JsonValue::makeString(evidenceQualityToString(ev.quality)));
        ej.set("shortSummary", JsonValue::makeString(ev.shortSummary));
        ej.set("detailedInspection", JsonValue::makeString(ev.detailedInspection));
        ej.set("foundAtLocationId", JsonValue::makeString(ev.foundAtLocationId));
        ej.set("foundTimeLabel", JsonValue::makeString(ev.foundTimeLabel));
        ej.set("markedImportant", JsonValue::makeBool(ev.markedImportant));
        evArr.pushBack(ej);
    }
    root.set("evidence", evArr);
    root.set("discoveredEvidenceCount", JsonValue::makeInt(discoveredCount));
    root.set("totalEvidenceCount", JsonValue::makeInt(totalEvidence));

    // Unlocked Notebook Entries
    JsonValue nbArr = JsonValue::makeArray();
    for (const auto& nb : state_.notebookEntries) {
        if (!nb.unlocked) continue;
        JsonValue nj = JsonValue::makeObject();
        nj.set("id", JsonValue::makeString(nb.id));
        nj.set("category", JsonValue::makeString(notebookCategoryToString(nb.category)));
        nj.set("title", JsonValue::makeString(nb.title));
        nj.set("detail", JsonValue::makeString(nb.detail));
        nj.set("source", JsonValue::makeString(nb.source));
        nbArr.pushBack(nj);
    }
    root.set("notebookEntries", nbArr);

    // Custom player notes
    JsonValue notesArr = JsonValue::makeArray();
    for (const auto& n : state_.playerNotes) {
        JsonValue nj = JsonValue::makeObject();
        nj.set("id", JsonValue::makeString(n.id));
        nj.set("timeLabel", JsonValue::makeString(n.timeLabel));
        nj.set("text", JsonValue::makeString(n.text));
        notesArr.pushBack(nj);
    }
    root.set("playerNotes", notesArr);

    // Stage 2: Recorded statements for Confrontation & Cross-Suspect Playback
    JsonValue stmtArr = JsonValue::makeArray();
    for (const auto& st : state_.recordedStatements) {
        if (!st.recorded) continue;
        JsonValue sj = JsonValue::makeObject();
        sj.set("id", JsonValue::makeString(st.id));
        sj.set("suspectId", JsonValue::makeString(st.suspectId));
        sj.set("suspectName", JsonValue::makeString(st.suspectName));
        sj.set("quote", JsonValue::makeString(st.quote));
        sj.set("contextNote", JsonValue::makeString(st.contextNote));
        sj.set("confronted", JsonValue::makeBool(st.confronted));
        stmtArr.pushBack(sj);
    }
    root.set("recordedStatements", stmtArr);

    // Stage 2: Red-String Deduction Board unlocked pins & connections
    JsonValue dedNodesArr = JsonValue::makeArray();
    for (const auto& dn : state_.deductionNodes) {
        if (!DeductionManager::isNodeUnlocked(state_, dn)) continue;
        JsonValue dj = JsonValue::makeObject();
        dj.set("id", JsonValue::makeString(dn.id));
        dj.set("label", JsonValue::makeString(dn.label));
        dj.set("kind", JsonValue::makeString(dn.kind));
        dj.set("xPercent", JsonValue::makeInt(dn.xPercent));
        dj.set("yPercent", JsonValue::makeInt(dn.yPercent));
        dedNodesArr.pushBack(dj);
    }
    root.set("deductionNodes", dedNodesArr);

    JsonValue dedConnsArr = JsonValue::makeArray();
    for (const auto& c : state_.deductionConnections) {
        JsonValue cj = JsonValue::makeObject();
        cj.set("id", JsonValue::makeString(c.id));
        cj.set("nodeA", JsonValue::makeString(c.nodeA));
        cj.set("nodeB", JsonValue::makeString(c.nodeB));
        cj.set("valid", JsonValue::makeBool(c.valid));
        cj.set("title", JsonValue::makeString(c.title));
        cj.set("summary", JsonValue::makeString(c.summary));
        cj.set("timeLabel", JsonValue::makeString(c.timeLabel));
        dedConnsArr.pushBack(cj);
    }
    root.set("deductionConnections", dedConnsArr);

    // Stage 2: Credit transaction log
    JsonValue creditArr = JsonValue::makeArray();
    for (const auto& tx : state_.creditLog) {
        JsonValue tj = JsonValue::makeObject();
        tj.set("id", JsonValue::makeString(tx.id));
        tj.set("reason", JsonValue::makeString(tx.reason));
        tj.set("delta", JsonValue::makeInt(tx.delta));
        tj.set("balanceAfter", JsonValue::makeInt(tx.balanceAfter));
        tj.set("timeLabel", JsonValue::makeString(tx.timeLabel));
        creditArr.pushBack(tj);
    }
    root.set("creditLog", creditArr);

    // Stage 3: Framing Twist, Simulated Desktop, Forensic Puzzles, Ending Report
    root.set("twistTriggered", JsonValue::makeBool(state_.twistTriggered));
    root.set("playerFramed", JsonValue::makeBool(state_.playerFramed));
    root.set("playerCleared", JsonValue::makeBool(state_.playerCleared));
    root.set("correctConfrontationsCount", JsonValue::makeInt(state_.correctConfrontationsCount));

    JsonValue deskObj = JsonValue::makeObject();
    deskObj.set("openedOnce", JsonValue::makeBool(state_.desktop.openedOnce));
    deskObj.set("lastStatus", JsonValue::makeString(state_.desktop.lastStatus));
    deskObj.set("telemetryScreenOpen", JsonValue::makeBool(state_.desktop.telemetryScreenOpen));

    JsonValue emArr = JsonValue::makeArray();
    for (const auto& em : state_.desktop.emails) {
        JsonValue ej = JsonValue::makeObject();
        ej.set("id", JsonValue::makeString(em.id));
        ej.set("sender", JsonValue::makeString(em.sender));
        ej.set("subject", JsonValue::makeString(em.subject));
        ej.set("timestamp", JsonValue::makeString(em.timestamp));
        ej.set("body", JsonValue::makeString(em.body));
        ej.set("read", JsonValue::makeBool(em.read));
        emArr.pushBack(ej);
    }
    deskObj.set("emails", emArr);

    JsonValue fld = JsonValue::makeObject();
    fld.set("id", JsonValue::makeString(state_.desktop.lockedFolder.id));
    fld.set("name", JsonValue::makeString(state_.desktop.lockedFolder.name));
    fld.set("locked", JsonValue::makeBool(state_.desktop.lockedFolder.locked));
    fld.set("passwordHint", JsonValue::makeString(state_.desktop.lockedFolder.passwordHint));
    fld.set("contentsSummary", JsonValue::makeString(
        state_.desktop.lockedFolder.locked ? "" : state_.desktop.lockedFolder.contentsSummary));
    deskObj.set("lockedFolder", fld);

    JsonValue df = JsonValue::makeObject();
    df.set("id", JsonValue::makeString(state_.desktop.deletedFile.id));
    df.set("filename", JsonValue::makeString(state_.desktop.deletedFile.filename));
    df.set("sizeLabel", JsonValue::makeString(state_.desktop.deletedFile.sizeLabel));
    df.set("sectorHint", JsonValue::makeString(state_.desktop.deletedFile.sectorHint));
    df.set("recovered", JsonValue::makeBool(state_.desktop.deletedFile.recovered));
    df.set("recoveredContent", JsonValue::makeString(
        state_.desktop.deletedFile.recovered ? state_.desktop.deletedFile.recoveredContent : ""));
    deskObj.set("deletedFile", df);

    JsonValue actArr = JsonValue::makeArray();
    for (const auto& act : state_.desktop.activityLog) {
        JsonValue aj = JsonValue::makeObject();
        aj.set("timestamp", JsonValue::makeString(act.timestamp));
        aj.set("actor", JsonValue::makeString(act.actor));
        aj.set("action", JsonValue::makeString(act.action));
        actArr.pushBack(aj);
    }
    deskObj.set("activityLog", actArr);
    root.set("desktop", deskObj);

    JsonValue puzArr = JsonValue::makeArray();
    for (const auto& pz : state_.puzzles) {
        JsonValue pj = JsonValue::makeObject();
        pj.set("id", JsonValue::makeString(pz.id));
        pj.set("title", JsonValue::makeString(pz.title));
        pj.set("type", JsonValue::makeString(pz.type));
        pj.set("prompt", JsonValue::makeString(pz.prompt));
        pj.set("timeLimitSeconds", JsonValue::makeInt(pz.timeLimitSeconds));
        pj.set("remainingSeconds", JsonValue::makeInt(PuzzleManager::getRemainingSeconds(pz)));
        pj.set("started", JsonValue::makeBool(pz.started));
        pj.set("solved", JsonValue::makeBool(pz.solved));
        pj.set("solvedInTime", JsonValue::makeBool(pz.solvedInTime));
        pj.set("hintUsed", JsonValue::makeBool(pz.hintUsed));
        pj.set("hintText", JsonValue::makeString(pz.hintUsed ? pz.hintText : ""));
        pj.set("successText", JsonValue::makeString(pz.solved ? pz.successText : ""));

        JsonValue fragArr = JsonValue::makeArray();
        for (const auto& f : pz.fragments) {
            fragArr.pushBack(JsonValue::makeString(f));
        }
        pj.set("fragments", fragArr);
        puzArr.pushBack(pj);
    }
    root.set("puzzles", puzArr);

    if (state_.ending.completed) {
        JsonValue endObj = JsonValue::makeObject();
        endObj.set("completed", JsonValue::makeBool(true));
        endObj.set("endingId", JsonValue::makeString(state_.ending.endingId));
        endObj.set("title", JsonValue::makeString(state_.ending.title));
        endObj.set("subtitle", JsonValue::makeString(state_.ending.subtitle));
        endObj.set("epilogue", JsonValue::makeString(state_.ending.epilogue));
        endObj.set("accusedSuspectId", JsonValue::makeString(state_.ending.accusedSuspectId));

        JsonValue sc = JsonValue::makeObject();
        sc.set("clueScore", JsonValue::makeInt(state_.ending.score.clueScore));
        sc.set("evidenceAccuracy", JsonValue::makeInt(state_.ending.score.evidenceAccuracy));
        sc.set("interrogationScore", JsonValue::makeInt(state_.ending.score.interrogationScore));
        sc.set("puzzleScore", JsonValue::makeInt(state_.ending.score.puzzleScore));
        sc.set("timeScore", JsonValue::makeInt(state_.ending.score.timeScore));
        sc.set("totalScore", JsonValue::makeInt(state_.ending.score.totalScore));
        sc.set("rankLetter", JsonValue::makeString(state_.ending.score.rankLetter));
        sc.set("rankTitle", JsonValue::makeString(state_.ending.score.rankTitle));
        endObj.set("score", sc);
        root.set("ending", endObj);
    }

    root.set("saves", getSaveSlotsJson());
    return root;
}
