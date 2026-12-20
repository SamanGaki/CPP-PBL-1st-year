# Ashen Hours: Case of the Midnight Lab

A single-player, offline psychological mystery set at **Ravencrest University**.

- **C++17 backend** (unchanged game rules): game state, evidence, branching dialogue, confrontation, deduction board, clock, credits, puzzles, endings, JSON saves, and a local HTTP server (Winsock2 / POSIX).
- **Browser frontend** (HTML/CSS/JS, no internet needed) served from `http://localhost:8080`.

## Run

| Platform | Command |
|---|---|
| Windows (MinGW g++) | double-click `.\run_windows.bat` |
| Linux / macOS | `./run_linux_mac.sh` (or `make run`) |
| CMake | `cmake -B build-cmake && cmake --build build-cmake` then run `build/ashen_hours` |

The browser opens automatically. Use `--no-browser` to disable, or pass a port: `ashen_hours 9000`.

## Visual & usability upgrades
- Cinematic main menu, typewriter intro with letterbox, case-file dossier with polaroid & timeline
- Redrawn animated room illustrations, portraits, campus night map and key art (`tools/gen/` regenerates the SVGs)
- Pulsing hotspot markers, highlight (H) and flashlight (F) modes, inspection card, travel fades and scene title cards
- Visual-novel interviews with mood auras, transcript, number-key choices
- Clue/credit/unlock toasts, tab badges, clue ring, night progress bar, "what next?" hint bar, first-run tutorial
- Paper notebook with facts / claims / theories stamps and search, evidence locker with A/B compare
- Corkboard with draggable cards and curved red strings, card-based confrontation and 5-step accusation wizard
- Richer forensic puzzles (CCTV, torn strips, signal waveform), simulated Lab OS window, animated ending with rank stamp
- Weather, lightning, grain and procedural audio (rain bed, thunder, per-room drone, foley); Settings: effects Full/Reduced, text speed, hints

Shortcuts: `1-7` tabs · `H` highlight · `F` flashlight · `C` confront · `Esc` pause/close · `1-9` dialogue · `Space` skip text · `?` tutorial.

## Layout
`src/` & `include/` C++ backend · `web/css` (theme, components, effects, screens, views, panels, modals) · `web/js` (one module per screen + fx, audio, tutorial, keyboard) · `web/assets` SVG art · `data/` config · `tools/gen/` art generator.
