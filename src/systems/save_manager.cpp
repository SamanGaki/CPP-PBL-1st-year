#include "systems/save_manager.h"
#include "data/case_data.h"
#include "systems/clock_manager.h"
#include "utils/string_utils.h"

#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace SaveManager {

namespace {

std::string slotPath(const std::string& baseDir, int slot) {
    return (fs::path(baseDir) / "saves" / ("slot_" + std::to_string(slot) + ".json")).string();
}

std::string settingsPath(const std::string& baseDir) {
    return (fs::path(baseDir) / "data" / "settings.json").string();
}

std::string currentTimestamp() {
    std::time_t now = std::time(nullptr);
    std::tm tmBuf{};
#ifdef _WIN32
    localtime_s(&tmBuf, &now);
#else
    localtime_r(&now, &tmBuf);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tmBuf);
    return std::string(buf);
}

bool readFileText(const std::string& path, std::string& outText) {
    std::ifstream in(path, std::ios::in | std::ios::binary);
    if (!in.is_open()) return false;
    std::ostringstream ss;
    ss << in.rdbuf();
    outText = ss.str();
    return true;
}

bool writeFileText(const std::string& path, const std::string& content) {
    fs::path p(path);
    if (p.has_parent_path()) {
        std::error_code ec;
        fs::create_directories(p.parent_path(), ec);
    }
    std::ofstream out(path, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;
    out << content;
    return out.good();
}

} // namespace

bool saveGame(const GameState& state, int slot, const std::string& baseDir, std::string& outMessage) {
    if (slot < 1 || slot > 3) {
        outMessage = "Invalid save slot (choose 1-3).";
        return false;
    }

    JsonValue root = JsonValue::makeObject();
    root.set("stageVersion", JsonValue::makeInt(state.stageVersion));
    root.set("savedAt", JsonValue::makeString(currentTimestamp()));
    root.set("phase", JsonValue::makeString(gamePhaseToString(
        state.phase == GamePhase::PAUSED ? GamePhase::EXPLORING : state.phase)));
    root.set("introStep", JsonValue::makeInt(state.introStep));
    root.set("currentLocationId", JsonValue::makeString(state.currentLocationId));
    root.set("activeSuspectId", JsonValue::makeString(state.activeSuspectId));
    root.set("activeDialogueNodeId", JsonValue::makeString(state.activeDialogueNodeId));
    root.set("campusTimeMinutes", JsonValue::makeInt(state.campusTimeMinutes));
    root.set("credits", JsonValue::makeInt(state.credits));

    JsonValue flagsObj = JsonValue::makeObject();
    for (const auto& kv : state.flags) {
        if (kv.second) flagsObj.set(kv.first, JsonValue::makeBool(true));
    }
    root.set("flags", flagsObj);

    JsonValue usedObj = JsonValue::makeObject();
    for (const auto& kv : state.usedDialogueChoices) {
        if (kv.second) usedObj.set(kv.first, JsonValue::makeBool(true));
    }
    root.set("usedDialogueChoices", usedObj);

    JsonValue usedConfObj = JsonValue::makeObject();
    for (const auto& kv : state.usedConfrontations) {
        if (kv.second) usedConfObj.set(kv.first, JsonValue::makeBool(true));
    }
    root.set("usedConfrontations", usedConfObj);

    JsonValue visitedArr = JsonValue::makeArray();
    JsonValue inspectedArr = JsonValue::makeArray();
    JsonValue completedArr = JsonValue::makeArray();
    for (const auto& loc : state.locations) {
        if (loc.visited) visitedArr.pushBack(JsonValue::makeString(loc.id));
        if (loc.completionRewarded) completedArr.pushBack(JsonValue::makeString(loc.id));
        for (const auto& hs : loc.hotspots) {
            if (hs.inspected) inspectedArr.pushBack(JsonValue::makeString(hs.id));
        }
    }
    root.set("visitedLocations", visitedArr);
    root.set("inspectedHotspots", inspectedArr);
    root.set("completedLocations", completedArr);

    JsonValue evArr = JsonValue::makeArray();
    for (const auto& ev : state.evidence) {
        if (ev.discovered) {
            JsonValue eObj = JsonValue::makeObject();
            eObj.set("id", JsonValue::makeString(ev.id));
            eObj.set("foundTimeLabel", JsonValue::makeString(ev.foundTimeLabel));
            eObj.set("markedImportant", JsonValue::makeBool(ev.markedImportant));
            evArr.pushBack(eObj);
        }
    }
    root.set("discoveredEvidence", evArr);

    JsonValue interviewedArr = JsonValue::makeArray();
    for (const auto& s : state.suspects) {
        if (s.interviewed) interviewedArr.pushBack(JsonValue::makeString(s.id));
    }
    root.set("interviewedSuspects", interviewedArr);

    JsonValue nbArr = JsonValue::makeArray();
    for (const auto& nb : state.notebookEntries) {
        if (nb.unlocked) nbArr.pushBack(JsonValue::makeString(nb.id));
    }
    root.set("unlockedNotebookIds", nbArr);

    JsonValue notesArr = JsonValue::makeArray();
    for (const auto& note : state.playerNotes) {
        JsonValue nObj = JsonValue::makeObject();
        nObj.set("id", JsonValue::makeString(note.id));
        nObj.set("timeLabel", JsonValue::makeString(note.timeLabel));
        nObj.set("text", JsonValue::makeString(note.text));
        notesArr.pushBack(nObj);
    }
    root.set("playerNotes", notesArr);

    // Stage 2 persistence
    JsonValue emotionsObj = JsonValue::makeObject();
    for (const auto& s : state.suspects) {
        emotionsObj.set(s.id, JsonValue::makeString(s.currentEmotion));
    }
    root.set("suspectEmotions", emotionsObj);

    JsonValue recStmtsArr = JsonValue::makeArray();
    JsonValue confStmtsArr = JsonValue::makeArray();
    for (const auto& st : state.recordedStatements) {
        if (st.recorded) recStmtsArr.pushBack(JsonValue::makeString(st.id));
        if (st.confronted) confStmtsArr.pushBack(JsonValue::makeString(st.id));
    }
    root.set("recordedStatements", recStmtsArr);
    root.set("confrontedStatements", confStmtsArr);

    JsonValue dedConnArr = JsonValue::makeArray();
    for (const auto& c : state.deductionConnections) {
        JsonValue cj = JsonValue::makeObject();
        cj.set("id", JsonValue::makeString(c.id));
        cj.set("nodeA", JsonValue::makeString(c.nodeA));
        cj.set("nodeB", JsonValue::makeString(c.nodeB));
        cj.set("valid", JsonValue::makeBool(c.valid));
        cj.set("title", JsonValue::makeString(c.title));
        cj.set("summary", JsonValue::makeString(c.summary));
        cj.set("timeLabel", JsonValue::makeString(c.timeLabel));
        dedConnArr.pushBack(cj);
    }
    root.set("deductionConnections", dedConnArr);

    JsonValue dynNbArr = JsonValue::makeArray();
    for (const auto& nb : state.notebookEntries) {
        if (nb.id.rfind("nb_false_", 0) == 0 && nb.unlocked) {
            JsonValue nj = JsonValue::makeObject();
            nj.set("id", JsonValue::makeString(nb.id));
            nj.set("title", JsonValue::makeString(nb.title));
            nj.set("detail", JsonValue::makeString(nb.detail));
            nj.set("source", JsonValue::makeString(nb.source));
            dynNbArr.pushBack(nj);
        }
    }
    root.set("dynamicTheoryEntries", dynNbArr);

    JsonValue creditArr = JsonValue::makeArray();
    for (const auto& tx : state.creditLog) {
        JsonValue tj = JsonValue::makeObject();
        tj.set("id", JsonValue::makeString(tx.id));
        tj.set("reason", JsonValue::makeString(tx.reason));
        tj.set("delta", JsonValue::makeInt(tx.delta));
        tj.set("balanceAfter", JsonValue::makeInt(tx.balanceAfter));
        tj.set("timeLabel", JsonValue::makeString(tx.timeLabel));
        creditArr.pushBack(tj);
    }
    root.set("creditLog", creditArr);

    // Stage 3 persistence: Twist, Desktop, Forensic Puzzles & Ending
    root.set("twistTriggered", JsonValue::makeBool(state.twistTriggered));
    root.set("playerFramed", JsonValue::makeBool(state.playerFramed));
    root.set("playerCleared", JsonValue::makeBool(state.playerCleared));
    root.set("correctConfrontationsCount", JsonValue::makeInt(state.correctConfrontationsCount));

    JsonValue deskObj = JsonValue::makeObject();
    deskObj.set("openedOnce", JsonValue::makeBool(state.desktop.openedOnce));
    deskObj.set("folderLocked", JsonValue::makeBool(state.desktop.lockedFolder.locked));
    deskObj.set("fileRecovered", JsonValue::makeBool(state.desktop.deletedFile.recovered));
    JsonValue readEmails = JsonValue::makeArray();
    for (const auto& em : state.desktop.emails) {
        if (em.read) readEmails.pushBack(JsonValue::makeString(em.id));
    }
    deskObj.set("readEmails", readEmails);
    JsonValue actArr = JsonValue::makeArray();
    for (const auto& act : state.desktop.activityLog) {
        JsonValue aj = JsonValue::makeObject();
        aj.set("timestamp", JsonValue::makeString(act.timestamp));
        aj.set("actor", JsonValue::makeString(act.actor));
        aj.set("action", JsonValue::makeString(act.action));
        actArr.pushBack(aj);
    }
    deskObj.set("activityLog", actArr);
    root.set("desktop", deskObj);

    JsonValue puzArr = JsonValue::makeArray();
    for (const auto& pz : state.puzzles) {
        JsonValue pj = JsonValue::makeObject();
        pj.set("id", JsonValue::makeString(pz.id));
        pj.set("started", JsonValue::makeBool(pz.started));
        pj.set("solved", JsonValue::makeBool(pz.solved));
        pj.set("solvedInTime", JsonValue::makeBool(pz.solvedInTime));
        pj.set("hintUsed", JsonValue::makeBool(pz.hintUsed));
        puzArr.pushBack(pj);
    }
    root.set("puzzles", puzArr);

    if (state.ending.completed) {
        JsonValue endObj = JsonValue::makeObject();
        endObj.set("completed", JsonValue::makeBool(true));
        endObj.set("endingId", JsonValue::makeString(state.ending.endingId));
        endObj.set("title", JsonValue::makeString(state.ending.title));
        endObj.set("subtitle", JsonValue::makeString(state.ending.subtitle));
        endObj.set("epilogue", JsonValue::makeString(state.ending.epilogue));
        endObj.set("accusedSuspectId", JsonValue::makeString(state.ending.accusedSuspectId));
        endObj.set("accusedMotiveId", JsonValue::makeString(state.ending.accusedMotiveId));
        endObj.set("timelineChoiceId", JsonValue::makeString(state.ending.timelineChoiceId));
        endObj.set("clueScore", JsonValue::makeInt(state.ending.score.clueScore));
        endObj.set("evidenceAccuracy", JsonValue::makeInt(state.ending.score.evidenceAccuracy));
        endObj.set("interrogationScore", JsonValue::makeInt(state.ending.score.interrogationScore));
        endObj.set("puzzleScore", JsonValue::makeInt(state.ending.score.puzzleScore));
        endObj.set("timeScore", JsonValue::makeInt(state.ending.score.timeScore));
        endObj.set("totalScore", JsonValue::makeInt(state.ending.score.totalScore));
        endObj.set("rankLetter", JsonValue::makeString(state.ending.score.rankLetter));
        endObj.set("rankTitle", JsonValue::makeString(state.ending.score.rankTitle));
        root.set("ending", endObj);
    }

    if (!writeFileText(slotPath(baseDir, slot), root.dump(2))) {
        outMessage = "Failed to write save slot " + std::to_string(slot) + ".";
        return false;
    }

    outMessage = "Investigation saved to Slot " + std::to_string(slot) + ".";
    return true;
}

bool loadGame(GameState& state, int slot, const std::string& baseDir, std::string& outMessage) {
    if (slot < 1 || slot > 3) {
        outMessage = "Invalid save slot (choose 1-3).";
        return false;
    }

    std::string raw;
    if (!readFileText(slotPath(baseDir, slot), raw)) {
        outMessage = "Save Slot " + std::to_string(slot) + " is empty.";
        return false;
    }

    JsonValue root;
    std::string parseErr;
    if (!JsonValue::parse(raw, root, parseErr) || !root.isObject()) {
        outMessage = "Save file corrupted: " + parseErr;
        return false;
    }

    CaseData::initializeNewCase(state);

    state.phase = gamePhaseFromString(root.getString("phase", "EXPLORING"));
    state.introStep = root.getInt("introStep", 0);
    state.currentLocationId = root.getString("currentLocationId", "lab_302");
    state.activeSuspectId = root.getString("activeSuspectId", "");
    state.activeDialogueNodeId = root.getString("activeDialogueNodeId", "");
    state.campusTimeMinutes = root.getInt("campusTimeMinutes", 1430);
    state.credits = root.getInt("credits", 100);

    JsonValue flagsVal = root.get("flags");
    for (const auto& kv : flagsVal.asObject()) {
        state.flags[kv.first] = kv.second.asBool(false);
    }
    JsonValue usedVal = root.get("usedDialogueChoices");
    for (const auto& kv : usedVal.asObject()) {
        state.usedDialogueChoices[kv.first] = kv.second.asBool(false);
    }

    JsonValue usedConfVal = root.get("usedConfrontations");
    for (const auto& kv : usedConfVal.asObject()) {
        state.usedConfrontations[kv.first] = kv.second.asBool(false);
    }

    JsonValue visitedVal = root.get("visitedLocations");
    for (const auto& v : visitedVal.asArray()) {
        std::string id = v.asString();
        for (auto& loc : state.locations) {
            if (loc.id == id) loc.visited = true;
        }
    }

    JsonValue completedVal = root.get("completedLocations");
    for (const auto& cId : completedVal.asArray()) {
        std::string id = cId.asString();
        for (auto& loc : state.locations) {
            if (loc.id == id) loc.completionRewarded = true;
        }
    }

    JsonValue inspectedVal = root.get("inspectedHotspots");
    for (const auto& h : inspectedVal.asArray()) {
        std::string id = h.asString();
        for (auto& loc : state.locations) {
            for (auto& hs : loc.hotspots) {
                if (hs.id == id) hs.inspected = true;
            }
        }
    }

    JsonValue discoveredVal = root.get("discoveredEvidence");
    for (const auto& e : discoveredVal.asArray()) {
        std::string id = e.getString("id");
        for (auto& ev : state.evidence) {
            if (ev.id == id) {
                ev.discovered = true;
                ev.foundTimeLabel = e.getString("foundTimeLabel");
                ev.markedImportant = e.getBool("markedImportant", false);
            }
        }
    }

    JsonValue interviewedVal = root.get("interviewedSuspects");
    for (const auto& sId : interviewedVal.asArray()) {
        std::string id = sId.asString();
        for (auto& s : state.suspects) {
            if (s.id == id) s.interviewed = true;
        }
    }

    JsonValue nbVal = root.get("unlockedNotebookIds");
    for (const auto& nbId : nbVal.asArray()) {
        std::string id = nbId.asString();
        for (auto& nb : state.notebookEntries) {
            if (nb.id == id) nb.unlocked = true;
        }
    }

    state.playerNotes.clear();
    JsonValue notesVal = root.get("playerNotes");
    for (const auto& n : notesVal.asArray()) {
        PlayerNote note;
        note.id = n.getString("id");
        note.timeLabel = n.getString("timeLabel");
        note.text = n.getString("text");
        if (!note.text.empty()) {
            state.playerNotes.push_back(note);
        }
    }

    // Stage 2 restoration
    JsonValue emotionsVal = root.get("suspectEmotions");
    for (const auto& kv : emotionsVal.asObject()) {
        for (auto& s : state.suspects) {
            if (s.id == kv.first) s.currentEmotion = kv.second.asString(s.currentEmotion);
        }
    }

    JsonValue recVal = root.get("recordedStatements");
    for (const auto& stId : recVal.asArray()) {
        std::string id = stId.asString();
        for (auto& st : state.recordedStatements) {
            if (st.id == id) st.recorded = true;
        }
    }

    JsonValue confVal = root.get("confrontedStatements");
    for (const auto& stId : confVal.asArray()) {
        std::string id = stId.asString();
        for (auto& st : state.recordedStatements) {
            if (st.id == id) st.confronted = true;
        }
    }

    state.deductionConnections.clear();
    JsonValue dedVal = root.get("deductionConnections");
    for (const auto& dc : dedVal.asArray()) {
        DeductionConnection conn;
        conn.id = dc.getString("id");
        conn.nodeA = dc.getString("nodeA");
        conn.nodeB = dc.getString("nodeB");
        conn.valid = dc.getBool("valid", false);
        conn.title = dc.getString("title");
        conn.summary = dc.getString("summary");
        conn.timeLabel = dc.getString("timeLabel");
        if (!conn.nodeA.empty() && !conn.nodeB.empty()) {
            state.deductionConnections.push_back(conn);
        }
    }

    JsonValue dynVal = root.get("dynamicTheoryEntries");
    for (const auto& dn : dynVal.asArray()) {
        NotebookEntry entry;
        entry.id = dn.getString("id");
        entry.category = NotebookCategory::UNVERIFIED_THEORY;
        entry.title = dn.getString("title");
        entry.detail = dn.getString("detail");
        entry.source = dn.getString("source", "Red-String Deduction Board");
        entry.unlocked = true;
        if (!entry.id.empty()) {
            state.notebookEntries.push_back(entry);
        }
    }

    state.creditLog.clear();
    JsonValue credVal = root.get("creditLog");
    for (const auto& txVal : credVal.asArray()) {
        CreditTransaction tx;
        tx.id = txVal.getString("id");
        tx.reason = txVal.getString("reason");
        tx.delta = txVal.getInt("delta", 0);
        tx.balanceAfter = txVal.getInt("balanceAfter", state.credits);
        tx.timeLabel = txVal.getString("timeLabel");
        state.creditLog.push_back(tx);
    }

    // Stage 3 restoration
    state.twistTriggered = root.getBool("twistTriggered", false);
    state.playerFramed = root.getBool("playerFramed", false);
    state.playerCleared = root.getBool("playerCleared", false);
    state.correctConfrontationsCount = root.getInt("correctConfrontationsCount", 0);

    JsonValue deskVal = root.get("desktop");
    if (deskVal.isObject()) {
        state.desktop.openedOnce = deskVal.getBool("openedOnce", false);
        state.desktop.lockedFolder.locked = deskVal.getBool("folderLocked", true);
        state.desktop.deletedFile.recovered = deskVal.getBool("fileRecovered", false);
        JsonValue readArr = deskVal.get("readEmails");
        for (const auto& rId : readArr.asArray()) {
            std::string id = rId.asString();
            for (auto& em : state.desktop.emails) {
                if (em.id == id) em.read = true;
            }
        }
        JsonValue actArr = deskVal.get("activityLog");
        if (!actArr.asArray().empty()) {
            state.desktop.activityLog.clear();
            for (const auto& a : actArr.asArray()) {
                DesktopActivityEntry ent;
                ent.timestamp = a.getString("timestamp");
                ent.actor = a.getString("actor");
                ent.action = a.getString("action");
                state.desktop.activityLog.push_back(ent);
            }
        }
    }

    JsonValue puzArr = root.get("puzzles");
    for (const auto& pv : puzArr.asArray()) {
        std::string id = pv.getString("id");
        for (auto& pz : state.puzzles) {
            if (pz.id == id) {
                pz.started = pv.getBool("started", false);
                pz.solved = pv.getBool("solved", false);
                pz.solvedInTime = pv.getBool("solvedInTime", false);
                pz.hintUsed = pv.getBool("hintUsed", false);
            }
        }
    }

    JsonValue endVal = root.get("ending");
    if (endVal.isObject() && endVal.getBool("completed", false)) {
        state.ending.completed = true;
        state.ending.endingId = endVal.getString("endingId");
        state.ending.title = endVal.getString("title");
        state.ending.subtitle = endVal.getString("subtitle");
        state.ending.epilogue = endVal.getString("epilogue");
        state.ending.accusedSuspectId = endVal.getString("accusedSuspectId");
        state.ending.accusedMotiveId = endVal.getString("accusedMotiveId");
        state.ending.timelineChoiceId = endVal.getString("timelineChoiceId");
        state.ending.score.clueScore = endVal.getInt("clueScore", 0);
        state.ending.score.evidenceAccuracy = endVal.getInt("evidenceAccuracy", 0);
        state.ending.score.interrogationScore = endVal.getInt("interrogationScore", 0);
        state.ending.score.puzzleScore = endVal.getInt("puzzleScore", 0);
        state.ending.score.timeScore = endVal.getInt("timeScore", 0);
        state.ending.score.totalScore = endVal.getInt("totalScore", 0);
        state.ending.score.rankLetter = endVal.getString("rankLetter", "D");
        state.ending.score.rankTitle = endVal.getString("rankTitle");
    }

    ClockManager::syncWorldToClock(state);
    if (state.playerFramed) {
        for (auto& loc : state.locations) {
            if (loc.id == "security_room") {
                loc.unlocked = false;
                loc.lockReason =
                    "SUSPENDED — Campus Security flagged your Ethics Badge #ETH-07 on Solvent Order #409. Clear your name first!";
            }
        }
    }

    outMessage = "Loaded investigation from Slot " + std::to_string(slot) + ".";
    state.lastFeedback = outMessage;
    return true;
}

JsonValue listSaveSlots(const std::string& baseDir) {
    JsonValue arr = JsonValue::makeArray();
    for (int slot = 1; slot <= 3; ++slot) {
        JsonValue item = JsonValue::makeObject();
        item.set("slot", JsonValue::makeInt(slot));

        std::string raw;
        JsonValue root;
        std::string err;
        if (readFileText(slotPath(baseDir, slot), raw) &&
            JsonValue::parse(raw, root, err) && root.isObject()) {
            item.set("exists", JsonValue::makeBool(true));
            item.set("savedAt", JsonValue::makeString(root.getString("savedAt", "")));
            item.set("locationId", JsonValue::makeString(root.getString("currentLocationId", "lab_302")));
            item.set("clockLabel", JsonValue::makeString(
                strutil::formatClockMinutes(root.getInt("campusTimeMinutes", 1430))));
            item.set("credits", JsonValue::makeInt(root.getInt("credits", 100)));
            item.set("evidenceCount", JsonValue::makeInt(
                static_cast<int>(root.get("discoveredEvidence").asArray().size())));
        } else {
            item.set("exists", JsonValue::makeBool(false));
        }
        arr.pushBack(item);
    }
    return arr;
}

void loadSettings(AudioSettings& settings, const std::string& baseDir) {
    std::string raw;
    if (!readFileText(settingsPath(baseDir), raw)) {
        return;
    }
    JsonValue root;
    std::string err;
    if (!JsonValue::parse(raw, root, err) || !root.isObject()) {
        return;
    }
    settings.masterVolume = root.getInt("masterVolume", 80);
    settings.musicVolume = root.getInt("musicVolume", 60);
    settings.sfxVolume = root.getInt("sfxVolume", 85);
    settings.muted = root.getBool("muted", false);
}

bool saveSettings(const AudioSettings& settings, const std::string& baseDir) {
    JsonValue root = JsonValue::makeObject();
    root.set("masterVolume", JsonValue::makeInt(settings.masterVolume));
    root.set("musicVolume", JsonValue::makeInt(settings.musicVolume));
    root.set("sfxVolume", JsonValue::makeInt(settings.sfxVolume));
    root.set("muted", JsonValue::makeBool(settings.muted));
    return writeFileText(settingsPath(baseDir), root.dump(2));
}

} // namespace SaveManager
