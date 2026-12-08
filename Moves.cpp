#include "Moves.hpp"
#include <fstream>

static Move allMoves[MAX_MOVES];   // 'static' keeps these private to this file
static int numMoves = 0;

bool loadMoves(const string& filename) {
    ifstream input(filename);
    if (!input) {
        return false;
    }

    numMoves = 0;
    while (numMoves < MAX_MOVES &&
           input >> allMoves[numMoves].name
                 >> allMoves[numMoves].damage
                 >> allMoves[numMoves].cost
                 >> allMoves[numMoves].defense 
                 >> allMoves[numMoves].isMagic){

        // turn underscores into spaces, e.g. Heavy_strike -> Heavy strike
        for (int i = 0; i < (int)allMoves[numMoves].name.length(); i++) {
            if (allMoves[numMoves].name[i] == '_') {
                allMoves[numMoves].name[i] = ' ';
            }
        }
        numMoves++;
    }
    return numMoves > 0;
}

const Move& getMove(int id) {
    if (id < 0 || id >= numMoves) {
        return allMoves[0];    // fall back to the first move on a bad id
    }
    return allMoves[id];
}

int moveCount() {
    return numMoves;
}

