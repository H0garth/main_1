#pragma once
#include <string>
using namespace std;

const int MAX_MOVES = 50;

class Move {
public:
    string name;
    int damage;
    int cost;
    int defense;
    int isMagic;  // 0 for physical, 1 for magical
};

bool loadMoves(const string& filename = "moves.txt");
const Move& getMove(int id);
int moveCount();

/* #include <string>
using namespace std;

//moves class
struct Move {
    string name;
    int damage;
    int cost;
    int defense;
};

// constructed moves
Move move1 = {"Slash", 5, 0, 0};
Move move2 = {"Defend", 0, 0, 5};
Move move3 = {"Heavy strike", 10, 5, 0};
Move move4 = {"deflecting blow", 5, 5, 5}; 
Move move5 = {"Fireball", 15, 10, 0};
     */
