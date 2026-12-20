#ifndef ASHEN_STAGE3_CASE_DATA_H
#define ASHEN_STAGE3_CASE_DATA_H

#include "models/game_state.h"

namespace Stage3CaseData {

// Populate Stage 3 simulated desktop, forensic mini-puzzles, twist alibi clues,
// and Stage 3 notebook entries.
void loadStage3Extensions(GameState& state);

} // namespace Stage3CaseData

#endif
