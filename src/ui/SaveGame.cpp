#include "ui/SaveGame.h"

#include <cstdio>
#include <fstream>
#include <string>

#include "game/GameRules.h"
#include "pathfinding/PathFinder.h"
#include "raylib.h"

namespace {

constexpr int kFormatVersion = 1;

// Saves are kept next to the program, so they are found from any folder.
std::string slotPath(int slot) {
    return std::string(GetApplicationDirectory()) + "save" +
           std::to_string(slot + 1) + ".txt";
}

// Each line of the file is a name followed by its values. Every value is
// checked, because a wrong one could crash the game later.
bool readName(std::istream& file, const std::string& expected) {
    std::string name;
    return file >> name && name == expected;
}

bool readNumber(std::istream& file, int min, int max, int& value) {
    return file >> value && value >= min && value <= max;
}

bool readSettings(std::istream& file, GameSettings& settings) {
    int mode = 0;
    int difficulty = 0;
    if (!readName(file, "mode") || !readNumber(file, 0, 1, mode) ||
        !readName(file, "difficulty") || !readNumber(file, 0, 2, difficulty)) {
        return false;
    }
    settings.mode = static_cast<GameMode>(mode);
    settings.difficulty = static_cast<Difficulty>(difficulty);
    return true;
}

bool readPlayer(std::istream& file, Player& player) {
    return readName(file, "player") &&
           readNumber(file, 0, kBoardSize - 1, player.position.row) &&
           readNumber(file, 0, kBoardSize - 1, player.position.col) &&
           readNumber(file, 0, kWallsPerPlayer, player.wallsLeft);
}

bool readWall(std::istream& file, Board& board) {
    Wall wall;
    int orientation = 0;
    if (!readName(file, "wall") ||
        !readNumber(file, 0, kBoardSize - 2, wall.row) ||
        !readNumber(file, 0, kBoardSize - 2, wall.col) ||
        !readNumber(file, 0, 1, orientation)) {
        return false;
    }
    wall.orientation = static_cast<WallOrientation>(orientation);
    for (const Wall& placed : board.walls()) {
        if (wallsConflict(placed, wall)) {
            return false;
        }
    }
    board.addWall(wall);
    return true;
}

bool readState(std::istream& file, GameState& state) {
    int currentPlayer = 0;
    if (!readName(file, "turn") || !readNumber(file, 0, 1, currentPlayer)) {
        return false;
    }
    state.currentPlayer = static_cast<PlayerId>(currentPlayer);

    int wallsPlaced = 0;
    for (Player& player : state.players) {
        if (!readPlayer(file, player)) {
            return false;
        }
        wallsPlaced += kWallsPerPlayer - player.wallsLeft;
    }
    for (int i = 0; i < wallsPlaced; ++i) {
        if (!readWall(file, state.board)) {
            return false;
        }
    }
    return !(state.players[0].position == state.players[1].position) &&
           !getWinner(state) && bothPlayersCanReachGoal(state);
}

std::optional<SavedGame> loadSlot(int slot) {
    std::ifstream file(slotPath(slot));
    SavedGame game;
    game.state = GameState::initial();

    int version = 0;
    long long createdAt = 0;
    if (!readName(file, "quoridor") ||
        !readNumber(file, kFormatVersion, kFormatVersion, version) ||
        !readName(file, "created") || !(file >> createdAt) ||
        !readSettings(file, game.settings) || !readState(file, game.state)) {
        return std::nullopt;
    }
    game.createdAt = static_cast<std::time_t>(createdAt);
    return game;
}

}  // namespace

SaveSlots loadSaveSlots() {
    SaveSlots saves;
    for (int slot = 0; slot < kSaveSlotCount; ++slot) {
        saves[slot] = loadSlot(slot);
    }
    return saves;
}

bool saveGame(int slot, const SavedGame& game) {
    std::ofstream file(slotPath(slot));
    file << "quoridor " << kFormatVersion << '\n'
         << "created " << static_cast<long long>(game.createdAt) << '\n'
         << "mode " << static_cast<int>(game.settings.mode) << '\n'
         << "difficulty " << static_cast<int>(game.settings.difficulty) << '\n'
         << "turn " << static_cast<int>(game.state.currentPlayer) << '\n';
    for (const Player& player : game.state.players) {
        file << "player " << player.position.row << ' ' << player.position.col
             << ' ' << player.wallsLeft << '\n';
    }
    for (const Wall& wall : game.state.board.walls()) {
        file << "wall " << wall.row << ' ' << wall.col << ' '
             << static_cast<int>(wall.orientation) << '\n';
    }
    file.close();
    return !file.fail();
}

void deleteSavedGame(int slot) {
    std::remove(slotPath(slot).c_str());
}
