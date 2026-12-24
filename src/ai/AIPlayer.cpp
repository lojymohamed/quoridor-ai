#include "ai/AIPlayer.h"

#include "ai/AlphaBeta.h"
#include "ai/GreedyAI.h"
#include "ai/Minimax.h"

std::unique_ptr<AIPlayer> createAIPlayer(Difficulty difficulty) {
    switch (difficulty) {
        case Difficulty::Easy:
            return std::make_unique<GreedyAI>();
        case Difficulty::Medium:
            return std::make_unique<Minimax>(kMediumDepth);
        case Difficulty::Hard:
            return std::make_unique<AlphaBeta>(kHardTimeLimit);
        default:
            // Keep the interface's never-null promise for unknown values.
            return std::make_unique<GreedyAI>();
    }
}
