#ifndef ASHEN_DIALOGUE_MANAGER_H
#define ASHEN_DIALOGUE_MANAGER_H

#include "models/game_state.h"
#include <string>
#include <vector>

namespace DialogueManager {

// Start talking to a suspect.
bool startDialogue(GameState& state, const std::string& suspectId, std::string& outMessage);

// Advance dialogue by selecting a choice ID on the current node.
bool chooseOption(GameState& state, const std::string& choiceId, std::string& outMessage);

// End the active dialogue and return to room exploration.
void closeDialogue(GameState& state);

// Return the choices currently unlocked & available for the active dialogue node.
std::vector<DialogueChoice> getAvailableChoices(const GameState& state, const DialogueNode& node);

} // namespace DialogueManager

#endif
