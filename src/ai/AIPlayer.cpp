#include "ai/AIPlayer.h"

#include "ai/RandomAI.h"

std::unique_ptr<AIPlayer> createAIPlayer(Difficulty difficulty) {
    // TODO (Member 3): create the AI for each level:
    //   - Easy: RandomAI or GreedyAI
    //   - Medium: Minimax with kMediumDepth
    //   - Hard: AlphaBeta with kHardTimeLimit
    return std::make_unique<RandomAI>();  // placeholder
}
