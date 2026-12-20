#ifndef ASHEN_STAGE2_CASE_DATA_H
#define ASHEN_STAGE2_CASE_DATA_H

#include "models/game_state.h"

namespace Stage2CaseData {

// Populate Stage 2 locations, expanded suspects, clues, statements,
// confrontation rules, and red-string deduction board data.
void loadStage2Extensions(GameState& state);

} // namespace Stage2CaseData

#endif
