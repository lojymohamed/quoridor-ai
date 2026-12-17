#include "ai/Minimax.h"

#include "ai/Evaluation.h"

Minimax::Minimax(int depth) : depth_(depth) {}

Move Minimax::chooseMove(const GameState& state) {
    // TODO (Member 3): search every legal move to depth_ and return the best
    // one. Count the nodes in stats_.
    stats_ = SearchStats{0, depth_};
    return Move{};  // placeholder, not a legal move
}

const SearchStats& Minimax::lastSearchStats() const {
    return stats_;
}
