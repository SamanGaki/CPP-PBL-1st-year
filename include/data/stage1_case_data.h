#ifndef ASHEN_STAGE1_CASE_DATA_H
#define ASHEN_STAGE1_CASE_DATA_H

#include "models/game_state.h"

namespace Stage1CaseData {

void loadBriefingAndIntro(GameState& state);
void loadLocations(GameState& state);
void loadEvidence(GameState& state);
void loadSuspects(GameState& state);
void loadNotebookEntries(GameState& state);

} // namespace Stage1CaseData

#endif
