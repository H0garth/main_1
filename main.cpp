#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <fstream>
#include <filesystem>
#include <limits>
#include <vector>
#include "rpg.hpp"
#include "constant.hpp"
#include "Moves.hpp"
#include "Enemy.hpp"
#include "combat.hpp"
#include "save.h"
#include "shop.hpp"
#include "quest.h"
using namespace std;

// ---------- helpers ----------

int randomInt(int min, int max) {
    static mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

// ---------- character ----------

Character createCharacter(const string& className, int hp, int mp,
                          double attack, double magic_attack, double defence) {
    Character c;
    c.name = "";
    c.className = className;
    c.level = 1;
    c.hp = hp;
    c.maxHp = hp;
    c.Mp = mp;
    c.maxMp = mp;
    c.attack = attack;
    c.magic_attack = magic_attack;
    c.defence = defence;
    c.xp = 0;
    c.xpToNextLevel = 100;
    c.gold = STARTING_GOLD;
    c.hpPotions = 0;
    c.mpPotions = 0;
    c.xpPotions = 0;
    c.Move_1 = 0;
    c.Move_2 = 1;
    c.Move_3 = 2;
    c.Move_4 = 3;
    c.questProgress = 0;
    return c;
}

// The classes the player can pick from
vector<Character> getClasses() {
    //                                 name       hp   mp  atk  magic  def
    Character fighter = createCharacter("Fighter", 130, 30, 1.0, 0.5, 1.5);
    Character rogue   = createCharacter("Rogue",   100, 50, 1.5, 1.0, 0.5);
    Character mage    = createCharacter("Mage",     70, 80, 0.5, 1.5, 1.0);

    // the mage swaps Heavy strike for Fireball
    mage.Move_3 = 3;    // Deflecting blow
    mage.Move_4 = 4;    // Fireball

    return { fighter, rogue, mage };
}

bool isAlive(const Character& c) {
    return c.hp > 0;
}

void printStats(const Character& c) {
    cout << "=== " << c.name << " the " << c.className << " ===" << endl
         << "Level: " << c.level << endl
         << "HP:    " << c.hp << "/" << c.maxHp << endl
         << "MP:    " << c.Mp << "/" << c.maxMp << endl
         << "Attack:       x" << c.attack << endl
         << "Magic attack: x" << c.magic_attack << endl
         << "Defence:      x" << c.defence << endl
         << "XP:    " << c.xp << "/" << c.xpToNextLevel << endl
         << "Gold:  " << c.gold << endl
         << "HP Potions: " << c.hpPotions << endl
         << "MP Potions: " << c.mpPotions << endl
         << "XP Potions: " << c.xpPotions << endl;
}

// ---------- levels ----------

void levelUp(Character& c) {
    cout << "level up"<< endl;
    c.level++;
    c.xpToNextLevel = c.xpToNextLevel + 50;
    c.maxHp += 10;
    c.maxMp += 5;
    c.hp = c.maxHp;
    c.Mp = c.maxMp; 
    c.attack += 0.2;
    c.defence +=0.2;
    c.magic_attack += 0.2 ;           // stat increase on level up
    printStats(c);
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

void town(Character& player) {
    int choice = 0;
    while (true) {
        cout << "\nYou have arrived in town. What would you like to do?" << endl
             << "1) Shop" << endl
             << "2) Look around" << endl
             << "3) Go off to the cave" << endl
             << "4) Continue on your quest" << endl
             << "> ";

        if (!(cin >> choice)) {
            if (cin.eof()) {
                cout << "Input closed. Leaving town." << endl;
                return;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number 1-4." << endl;
            continue;
        }

        if (choice == 1) {
            runShop(player);
        } else if (choice == 2) {
            const vector<string> dialogues = {
                "The town square is bustling with people.",
                "A merchant waves as you pass by.",
                "You hear music coming from the inn."
            };

            cout << dialogues[randomInt(0, 2)] << endl;
        } else if (choice == 3) {
            cout << "The cave is not available yet." << endl;
        } else if (choice == 4) {
            cout << "You continue on your quest." << endl;
            return;
        } else {
            cout << "Invalid option." << endl;
        }
    }
}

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
        town(player);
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
        Enemy goblin = makeGoblin();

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
            cout << "The player gained 100Xp" << endl;
            gainXp(player, 100);          // quest reward goes here
            // startQuest2(player);         // uncomment once quest 2 is written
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

    if (player.questProgress >= 3) {
        town(player);
    }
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
                start = 0;               // stay in the menu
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

        vector<Character> classes = getClasses();
        int classCount = (int)classes.size();
        int choice = 0;

        do {
            cout << endl << "Choose your class:" << endl;
            for (int i = 0; i < classCount; i++) {
                const Character& c = classes[i];
                cout << i + 1 << ") " << c.className
                     << " (HP " << c.maxHp
                     << ", MP " << c.maxMp
                     << ", attack x" << c.attack
                     << ", magic x" << c.magic_attack
                     << ", defence x" << c.defence << ")" << endl;
            }
            cout << "> ";
            cin >> choice;

            if (!cin) {
                if (cin.eof()) {
                    cout << "Input closed. Exiting." << endl;
                    return 0;
                }
                cin.clear();
                cin.ignore(1000, '\n');
                choice = 0;
            }
            if (choice < 1 || choice > classCount) {
                cout << "Invalid choice. Please try again." << endl;
            }
        } while (choice < 1 || choice > classCount);

        player = classes[choice - 1];    // copy the chosen class
        player.name = playerName;
        printStats(player);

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