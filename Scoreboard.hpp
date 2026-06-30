#pragma once

// ============================================================
//  Scoreboard.hpp
//  Tracks match results across replays within a session.
// ============================================================
class Scoreboard {
public:
    int xWins = 0;
    int oWins = 0;
    int draws = 0;

    void recordWin(char player) {
        if (player == 'X') xWins++;
        else oWins++;
    }

    void recordDraw() {
        draws++;
    }

    void reset() {
        xWins = 0;
        oWins = 0;
        draws = 0;
    }
};
