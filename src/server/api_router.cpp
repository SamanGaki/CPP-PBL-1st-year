#include "server/api_router.h"
#include "utils/json.h"

namespace ApiRouter {

namespace {

HttpResponse jsonResponse(int statusCode, bool ok, const std::string& message, const GameEngine& engine) {
    JsonValue payload = JsonValue::makeObject();
    payload.set("ok", JsonValue::makeBool(ok));
    payload.set("message", JsonValue::makeString(message));
    payload.set("state", engine.toStateJson());
    return {statusCode, "application/json; charset=utf-8", payload.dump(0)};
}

bool parseBodyObject(const HttpRequest& req, JsonValue& outObj, std::string& outErr) {
    if (req.body.empty()) {
        outObj = JsonValue::makeObject();
        return true;
    }
    if (!JsonValue::parse(req.body, outObj, outErr) || !outObj.isObject()) {
        outErr = "Invalid JSON request body.";
        return false;
    }
    return true;
}

} // namespace

HttpResponse handleRequest(GameEngine& engine, const HttpRequest& req) {
    if (req.method == "GET" && req.path == "/api/state") {
        return jsonResponse(200, true, "State fetched.", engine);
    }

    if (req.method == "GET" && req.path == "/api/saves") {
        JsonValue res = JsonValue::makeObject();
        res.set("ok", JsonValue::makeBool(true));
        res.set("saves", engine.getSaveSlotsJson());
        return {200, "application/json; charset=utf-8", res.dump(0)};
    }

    if (req.method != "POST") {
        return jsonResponse(405, false, "Method not allowed.", engine);
    }

    JsonValue body;
    std::string parseErr;
    if (!parseBodyObject(req, body, parseErr)) {
        return jsonResponse(400, false, parseErr, engine);
    }

    std::string msg;
    if (req.path == "/api/game/new") {
        engine.startNewGame();
        return jsonResponse(200, true, "New investigation started.", engine);
    }
    if (req.path == "/api/game/advance-intro") {
        bool ok = engine.advanceIntro();
        return jsonResponse(200, ok, ok ? "Intro advanced." : "Not in intro phase.", engine);
    }
    if (req.path == "/api/game/skip-intro") {
        engine.skipIntroToBriefing();
        return jsonResponse(200, true, "Moved to case briefing.", engine);
    }
    if (req.path == "/api/game/start-explore") {
        engine.startExploration();
        return jsonResponse(200, true, "Investigation active.", engine);
    }
    if (req.path == "/api/game/pause") {
        bool paused = body.getBool("paused", true);
        engine.setPaused(paused);
        return jsonResponse(200, true, paused ? "Game paused." : "Game resumed.", engine);
    }
    if (req.path == "/api/game/menu") {
        engine.returnToMainMenu();
        return jsonResponse(200, true, "Returned to main menu.", engine);
    }
    if (req.path == "/api/game/exit") {
        engine.requestExit();
        return jsonResponse(200, true, "Shutting down local server. You may close this browser tab.", engine);
    }
    if (req.path == "/api/game/save") {
        int slot = body.getInt("slot", 1);
        bool ok = engine.saveToSlot(slot, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/game/load") {
        int slot = body.getInt("slot", 1);
        bool ok = engine.loadFromSlot(slot, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/settings") {
        int master = body.getInt("masterVolume", 80);
        int music = body.getInt("musicVolume", 60);
        int sfx = body.getInt("sfxVolume", 85);
        bool muted = body.getBool("muted", false);
        engine.updateSettings(master, music, sfx, muted);
        return jsonResponse(200, true, "Audio settings saved.", engine);
    }
    if (req.path == "/api/location/enter") {
        std::string locId = body.getString("locationId");
        bool ok = engine.enterLocation(locId, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/hotspot/inspect") {
        std::string hsId = body.getString("hotspotId");
        bool ok = engine.inspectHotspot(hsId, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/dialogue/start") {
        std::string suspectId = body.getString("suspectId");
        bool ok = engine.startDialogue(suspectId, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/dialogue/choose") {
        std::string choiceId = body.getString("choiceId");
        bool ok = engine.chooseDialogueOption(choiceId, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/dialogue/close") {
        engine.closeDialogue();
        return jsonResponse(200, true, "Closed dialogue.", engine);
    }
    if (req.path == "/api/evidence/mark") {
        std::string evId = body.getString("evidenceId");
        bool ok = engine.toggleEvidenceImportant(evId, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/evidence/compare") {
        std::string idA = body.getString("idA");
        std::string idB = body.getString("idB");
        bool ok = engine.compareEvidence(idA, idB, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/notebook/note") {
        std::string text = body.getString("text");
        bool ok = engine.addPlayerNote(text, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/notebook/delete-note") {
        std::string noteId = body.getString("noteId");
        bool ok = engine.deletePlayerNote(noteId, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/confrontation/present") {
        std::string targetSuspectId = body.getString("targetSuspectId");
        std::string statementId = body.getString("statementId");
        std::string evidenceId = body.getString("evidenceId");
        bool ok = engine.presentConfrontation(targetSuspectId, statementId, evidenceId, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/deduction/connect") {
        std::string nodeA = body.getString("nodeA");
        std::string nodeB = body.getString("nodeB");
        bool ok = engine.connectDeductionNodes(nodeA, nodeB, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/clock/advance") {
        int minutes = body.getInt("minutes", 10);
        bool ok = engine.advanceClock(minutes, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/desktop/open") {
        bool ok = engine.openDesktop(msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/desktop/read-email") {
        bool ok = engine.readDesktopEmail(body.getString("emailId"), msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/desktop/unlock-folder") {
        bool ok = engine.unlockDesktopFolder(body.getString("password"), msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/desktop/recover-file") {
        bool ok = engine.recoverDesktopFile(body.getString("recoveryCode"), msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/desktop/telemetry-open") {
        bool open = body.getBool("open", true);
        bool ok = engine.setTelemetryScreen(open, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/desktop/telemetry-poll") {
        bool triggered = false;
        int remaining = 60;
        engine.pollTelemetrySecret(triggered, remaining);
        JsonValue payload = JsonValue::makeObject();
        payload.set("ok", JsonValue::makeBool(true));
        payload.set("triggered", JsonValue::makeBool(triggered));
        payload.set("remainingSeconds", JsonValue::makeInt(remaining));
        payload.set("message", JsonValue::makeString(
            triggered ? "Dead-Man's-Switch broadcast triggered!" : "Carrier handshake listening..."));
        payload.set("state", engine.toStateJson());
        return {200, "application/json; charset=utf-8", payload.dump(0)};
    }
    if (req.path == "/api/puzzle/start") {
        bool ok = engine.startPuzzle(body.getString("puzzleId"), msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/puzzle/hint") {
        bool ok = engine.requestPuzzleHint(body.getString("puzzleId"), msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/puzzle/submit") {
        bool ok = engine.submitPuzzle(
            body.getString("puzzleId"),
            body.getInt("brightness", 0),
            body.getInt("contrast", 0),
            body.getString("answer"),
            msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/twist/clear-name") {
        std::vector<std::string> evIds;
        JsonValue arrVal = body.get("evidenceIds");
        for (const auto& item : arrVal.asArray()) {
            evIds.push_back(item.asString());
        }
        bool ok = engine.clearPlayerName(evIds, msg);
        return jsonResponse(200, ok, msg, engine);
    }
    if (req.path == "/api/game/accuse") {
        std::vector<std::string> evIds;
        JsonValue arrVal = body.get("evidenceIds");
        for (const auto& item : arrVal.asArray()) {
            evIds.push_back(item.asString());
        }
        bool ok = engine.submitAccusation(
            body.getString("culpritId"),
            body.getString("motiveId"),
            evIds,
            body.getString("timelineChoiceId"),
            msg);
        return jsonResponse(200, ok, msg, engine);
    }

    return jsonResponse(404, false, "Unknown API endpoint: " + req.path, engine);
}

} // namespace ApiRouter
