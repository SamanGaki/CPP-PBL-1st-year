#ifndef ASHEN_CASE_DATA_H
#define ASHEN_CASE_DATA_H

#include "models/game_state.h"

namespace CaseData {

// Populate a fresh GameState with all case definitions, rooms, suspects, and initial notebook items.
void initializeNewCase(GameState& state);

} // namespace CaseData

#endif
