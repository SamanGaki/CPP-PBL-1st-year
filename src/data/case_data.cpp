#include "data/case_data.h"
#include "data/stage1_case_data.h"
#include "data/stage2_case_data.h"
#include "data/stage3_case_data.h"

namespace CaseData {

void initializeNewCase(GameState& state) {
    AudioSettings preservedSettings = state.settings;

    state = GameState{};
    state.settings = preservedSettings;
    state.stageVersion = 3;
    state.phase = GamePhase::INTRO;
    state.introStep = 0;
    state.currentLocationId = "lab_302";
    state.campusTimeMinutes = 23 * 60 + 45; // 11:45 PM
    state.credits = 100;

    Stage1CaseData::loadBriefingAndIntro(state);
    Stage1CaseData::loadLocations(state);
    Stage1CaseData::loadEvidence(state);
    Stage1CaseData::loadSuspects(state);
    Stage1CaseData::loadNotebookEntries(state);
    Stage2CaseData::loadStage2Extensions(state);
    Stage3CaseData::loadStage3Extensions(state);

    state.lastFeedback = "Investigation started. Review the opening sequence and case briefing.";
}

} // namespace CaseData
