#pragma once
#include <array>

class TicTacToe {
public:
    TicTacToe() { reset(); }

    void reset() {
        currentPlayer = 'X';
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                board[i][j] = ' ';
        winLine = { -1, -1, -1, -1, -1, -1 };
    }

    char getCell(int r, int c) const { return board[r][c]; }

    bool makeMove(int r, int c) {
        if (r < 0 || r > 2 || c < 0 || c > 2) return false;
        if (board[r][c] != ' ') return false;

        board[r][c] = currentPlayer;
        return true;
    }

    void undoMove(int r, int c) {
        board[r][c] = ' ';
    }

    void switchPlayer() {
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }

    bool checkWin(char p) {
        for (int i = 0; i < 3; i++) {
            if (board[i][0] == p && board[i][1] == p && board[i][2] == p) {
                winLine = { i, 0, i, 2, -1, -1 };
                return true;
            }
            if (board[0][i] == p && board[1][i] == p && board[2][i] == p) {
                winLine = { 0, i, 2, i, -1, -1 };
                return true;
            }
        }

        if (board[0][0] == p && board[1][1] == p && board[2][2] == p) {
            winLine = { 0, 0, 2, 2, -1, -1 };
            return true;
        }

        if (board[0][2] == p && board[1][1] == p && board[2][0] == p) {
            winLine = { 0, 2, 2, 0, -1, -1 };
            return true;
        }
        return false;
    }

    bool isDraw() const {
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (board[i][j] == ' ')
                    return false;
        return true;
    }

    // Returns {r1, c1, r2, c2} of the last detected winning line.
    std::array<int, 4> getWinningLine() const {
        return { winLine[0], winLine[1], winLine[2], winLine[3] };
    }

    char currentPlayer;


    void setCell(int row, int col, char value) {
        board[row][col] = value;
    }

    char getCurrentPlayer() const {
        return currentPlayer;
    }

    void setCurrentPlayer(char p) {
        currentPlayer = p;
    }

private:
    char board[3][3];
    std::array<int, 6> winLine; // r1, c1, r2, c2, unused, unused
};
