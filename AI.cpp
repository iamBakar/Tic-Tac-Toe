#include "AI.hpp"
#include <cstdlib>
#include <ctime>
#include <algorithm>

namespace AI {

    void randomMove(TicTacToe& game) {
        int r, c;
        do {
            r = rand() % 3;
            c = rand() % 3;
        } while (!game.makeMove(r, c));
    }


    // minimax condition -> used ai to learn 
    int minimax(TicTacToe& game, bool isMax, int depth) {

        if (game.checkWin('O')) return 10 - depth;
        if (game.checkWin('X')) return depth - 10;
        if (game.isDraw()) return 0;

        if (isMax) { // AI = O
            int best = -1000;

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {

                    if (game.getCell(i, j) == ' ') {

                        // FORCE O move
                        game.setCell(i, j, 'O');

                        int score = minimax(game, false, depth + 1);

                        // UNDO
                        game.setCell(i, j, ' ');

                        best = std::max(best, score);
                    }
                }
            }
            return best;
        }
        else { // PLAYER = X
            int best = 1000;

            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {

                    if (game.getCell(i, j) == ' ') {

                        // FORCE X move
                        game.setCell(i, j, 'X');

                        int score = minimax(game, true, depth + 1);

                        // UNDO
                        game.setCell(i, j, ' ');

                        best = std::min(best, score);
                    }
                }
            }
            return best;
        }
    }


    void bestMove(TicTacToe& game) {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                if (game.getCell(i, j) == ' ') {

                    game.setCell(i, j, 'O');

                    if (game.checkWin('O')) {
                        game.makeMove(i, j);
                        return;
                    }

                    game.setCell(i, j, ' ');
                }
            }
        }

        //  2. BLOCK PLAYER
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                if (game.getCell(i, j) == ' ') {

                    game.setCell(i, j, 'X');

                    if (game.checkWin('X')) {
                        game.setCell(i, j, ' ');
                        game.makeMove(i, j);
                        return;
                    }

                    game.setCell(i, j, ' ');
                }
            }
        }

        //  3. MINIMAX
        int bestScore = -1000;
        int r = -1, c = -1;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                if (game.getCell(i, j) == ' ') {

                    game.setCell(i, j, 'O');

                    int score = minimax(game, false, 0);

                    game.setCell(i, j, ' ');

                    if (score > bestScore) {
                        bestScore = score;
                        r = i; c = j;
                    }
                    else if (score == bestScore) {
                        if (rand() % 2 == 0) {
                            r = i; c = j;
                        }
                    }
                }
            }
        }

        if (r != -1)
            game.makeMove(r, c);
    }

    void mediumMove(TicTacToe& game) {
        int choice = rand() % 4;

        if (choice == 0)
            randomMove(game);
        else
            bestMove(game);
    }

    void makeAIMove(TicTacToe& game, int difficulty) {

        static bool init = false;
        if (!init) {
            srand(time(0));
            init = true;
        }

        switch (difficulty) {
        case 1: randomMove(game); break;
        case 2: mediumMove(game); break;
        case 3: bestMove(game); break;
        default: bestMove(game); break;
        }
    }
} 