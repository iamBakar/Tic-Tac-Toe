#pragma once
#include "TicTacToe.hpp"

// ============================================================
//  AI.hpp
//  Difficulty-based opponent logic — ported from the original
//  console version (random / mixed / minimax).
// ============================================================
namespace AI {

    // Easy: picks any open cell at random.
    void randomMove(TicTacToe& game);

    // Hard: unbeatable minimax search.
    int  minimax(TicTacToe& game, bool isMax);
    void bestMove(TicTacToe& game);

    // Medium: 50/50 random vs. best move.
    void mediumMove(TicTacToe& game);

    // Dispatch helper: difficulty is 1 = Easy, 2 = Medium, 3 = Hard.
    void makeAIMove(TicTacToe& game, int difficulty);

} // namespace AI
