#ifndef ASHEN_DESKTOP_MANAGER_H
#define ASHEN_DESKTOP_MANAGER_H

#include "models/game_state.h"
#include <string>

namespace DesktopManager {

// Open the simulated Lab/Security OS screen.
bool openDesktop(GameState& state, std::string& outMessage);

// Read a simulated email and unlock any attached evidence/notebook lead.
bool readEmail(GameState& state, const std::string& emailId, std::string& outMessage);

// Attempt to unlock the password-protected folder on the simulated desktop.
bool unlockFolder(GameState& state, const std::string& password, std::string& outMessage);

// Attempt to recover the wiped audit/relay file via sector/code validation.
bool recoverDeletedFile(GameState& state, const std::string& recoveryCode, std::string& outMessage);

// Open or close the recovered Lab Telemetry viewer (tracks 60s secret ending timer).
bool setTelemetryScreen(GameState& state, bool open, std::string& outMessage);

// Check elapsed time on the recovered telemetry screen; triggers Secret Ending at >= 60s.
bool pollTelemetrySecret(GameState& state, bool& outTriggered, int& outRemainingSeconds);

} // namespace DesktopManager

#endif
