
#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <fstream>
#include <filesystem>
#include "rpg.hpp"
#include "Moves.hpp"
#include "Enemy.hpp"
#include "combat.hpp"
#include "save.h"
#include "quest.h"
using namespace std;

// ---------- helpers ----------

int randomInt(int min, int max) {
    static mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

// ---------- character ----------

Character createCharacter(const string& name, int hp, int mp) {
    Character c;
    c.name = name;
    c.level = 1;
    c.hp = hp;
    c.maxHp = hp;
    c.Mp = mp;
    c.maxMp = mp;
    c.xp = 0;
    c.xpToNextLevel = 100;
    c.gold = 0;
    c.Move_1 = 0;
    c.Move_2 = 1;
    c.Move_3 = 2;
    c.Move_4 = 3;
    c.questProgress = 0;
    return c;
}

bool isAlive(const Character& c) {
    return c.hp > 0;
}

void printStats(const Character& c) {
    cout << "=== " << c.name << " ===" << endl
         << "Level: " << c.level << endl
         << "HP:    " << c.hp << "/" << c.maxHp << endl
         << "MP:    " << c.Mp << "/" << c.maxMp << endl
         << "XP:    " << c.xp << "/" << c.xpToNextLevel << endl
         << "Gold:  " << c.gold << endl;
}

// ---------- levels ----------

void levelUp(Character& c) {
    c.level++;
    c.xpToNextLevel = c.xpToNextLevel + 50;
    c.maxHp += 10;
    c.maxMp += 5;
    c.hp = c.maxHp;
    c.Mp = c.maxMp;
}

bool gainXp(Character& c, int amount) {
    c.xp += amount;
    bool leveledUp = false;
    while (c.xp >= c.xpToNextLevel) {
        c.xp -= c.xpToNextLevel;
        levelUp(c);
        leveledUp = true;
    }
    return leveledUp;
}

// ---------- quests ----------

void startQuest2(Character& player){
    int caveorforest = 0;
    
    printWithDelay("The wind has been taken from the goblins and" + player.name + "has emerged victorious.");
    printWithDelay("The forest still calls out your name. Continue forward brave traveller!");
    printWithDelay(player.name + " recovers from the victory, and proceeds where they were going. ");
    cout<<"A sign appears, diverging two paths before " + player.name + ", will they turn Left(1) into a cave or Right(2) deeper into the forest?" << endl;
    cin >> caveorforest;

    if (caveorforest == 1){
    LeftForest(player);
    };
    
    if (caveorforest == 2){
    RightForest(player);
    };

}

void startQuest1(Character& player) {
    if (player.questProgress >= 3) {
        cout << "QUEST 1 - Goblin Ambush COMPLETE" << endl;
        return;
    }

    if (player.questProgress == 0) {
        printWithDelay(player.name + " arises from their slumber and ventures out into the forest where the path towards The Treasure begins.");
        printWithDelay("The path winds and bends when suddenly " + player.name + " trips and falls, feeling a net hoist them up into the air.");
        printWithDelay("As " + player.name + " cuts themselves free, they see a group of goblins surrounding them. It's time to put their skills to the test!");
        player.questProgress = 1;
        if (!saveGame(player)) {
            cout << "Could not save quest progress." << endl;
        }
    }

    char retry;
    do {
        retry = 'N';
        cout << "ENTER BATTLE - QUEST 1" << endl;
        Enemy goblin("Goblin", 20);

        if (fight(player, goblin)) {
            cout << "The wind has been taken from the goblins and PLACENAME has emerged victorious." << endl;
            cout << "The forest still calls out your name. Continue forward brave traveller!" << endl;
            cout << "QUEST 1 - Goblin Ambush COMPLETE" << endl;
            player.questProgress = 3;
            if (!saveGame(player)) {
                cout << "Could not save quest progress." << endl;
            }
            // gainXp(player, 50);          // quest reward goes here
            startQuest2(player);         // uncomment once quest 2 is written
        }
        else {
            if (!isAlive(player)) {
                cout << "The goblins have proven to be too much for PLACENAME and they have been defeated." << endl;
            }
            cout << "Retry? (Y/N)" << endl;
            cin >> retry;
            if (!cin) {
                cin.clear();
                if (cin.eof()) {
                    cout << "Input closed. Ending the quest." << endl;
                    break;
                }
            }
            if (retry == 'Y' || retry == 'y') {
                player.hp = player.maxHp;   // a retry starts at full health
            }
        }
    } while (retry == 'Y' || retry == 'y');
}





// ---------- main ----------

int main() {
    const string movesFile = "moves.txt";
    ifstream movesFileCheck(movesFile);
    if (!movesFileCheck) {
        cout << "Could not find moves.txt." << endl;
        return 1;
    }
    movesFileCheck.close();

    if (!loadMoves(movesFile)) {
        cout << "Could not find moves.txt." << endl;
        return 1;
    }

    int start = 0;

    cout << "Welcome to Marc's Magic Adventure!" << endl;

    Character player;
    bool loadedSave = false;

    do {
        cout << "1) New game" << endl;
        cout << "2) Load saved game" << endl;
        cin >> start;

        if (!cin) {
            if (cin.eof()) {
                cout << "Input closed. Exiting." << endl;
                return 0;
            }
            cin.clear();                 // recovers if letters were typed
            cin.ignore(1000, '\n');
            cout << "Invalid choice. Please try again." << endl;
            continue;
        }

        if (start == 2) {
            loadedSave = loadGame(player);
            if (!loadedSave) {
                cout << "No valid character.txt save was found." << endl;
                cout << "Please choose 1 to start a new game." << endl;
            }
        }
    } while (start != 1 && start != 2);

    if (start == 1) {
        string playerName;
        cout << "Enter your name: ";
        cin >> playerName;
        if (!cin) {
            cout << "Input closed. Exiting." << endl;
            return 0;
        }

        player = createCharacter(playerName, 100, 50);
        if (!saveGame(player)) {
            cout << "Could not create character.txt." << endl;
        } else {
            cout << "New save created: character.txt" << endl;
        }
    } else if (!loadedSave) {
        return 0;
    }

    printWithDelay("Loading...");
    startQuest1(player);

    return 0;
}