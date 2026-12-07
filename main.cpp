#include <iostream>
#include <fstream>
#include <random>
#include <chrono>
#include <thread>
#include "rpg.hpp"
#include "Moves.hpp"
#include "Enemy.hpp"
#include "combat.hpp"
using namespace std;

// ---------- helpers ----------

int randomInt(int min, int max) {
    static mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(min, max);
    return dist(rng);
}

void printWithDelay(const string& message) {
    cout << message << endl;
    this_thread::sleep_for(chrono::seconds(3));
}

int loadQuestProgress() {
    ifstream saveFile("save.txt");
    int questProgress = 0;
    if (saveFile >> questProgress && questProgress >= 0) {
        return questProgress;
    }
    return 0;
}

void saveQuestProgress(int questProgress) {
    ofstream saveFile("save.txt");
    if (saveFile) {
        saveFile << questProgress << endl;
    }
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

void startQuest1(Character& player, int& questProgress) {
    printWithDelay("NAME arises from their slumber and ventures out into the forest where the path towards PLACENAME begins.");
    printWithDelay("The path winds and bends when suddenly NAME trips and falls, feeling a net hoist them up into the air.");
    printWithDelay("As PLACENAME cuts themselves free, they see a group of goblins surrounding them. It's time to put their skills to the ...");   // <-- keep your original full line here

    char retry;
    do {
        retry = 'N';
        cout << "ENTER BATTLE - QUEST 1" << endl;
        Enemy goblin("Goblin", 20);

        if (fight(player, goblin)) {
            cout << "The wind has been taken from the goblins and PLACENAME has emerged victorious." << endl;
            cout << "The forest still calls out your name. Continue forward brave traveller!" << endl;
            cout << "QUEST 1 - Goblin Ambush COMPLETE" << endl;
            questProgress = 1;
            saveQuestProgress(questProgress);
            // gainXp(player, 50);          // quest reward goes here
            // startQuest2(player);         // uncomment once quest 2 is written
        }
        else {
            if (!isAlive(player)) {
                cout << "The goblins have proven to be too much for PLACENAME and they have been defeated." << endl;
            }
            cout << "Retry? (Y/N)" << endl;
            cin >> retry;
            if (retry == 'Y' || retry == 'y') {
                player.hp = player.maxHp;   // a retry starts at full health
            }
        }
    } while (retry == 'Y' || retry == 'y');
}

/*
void startQuest2() {
    ... paste your existing startQuest2 / LeftForest / RightForest code here ...
}
*/

// ---------- main ----------

int main() {
    if (!loadMoves()) {
        cout << "Could not load moves.txt" << endl;
        return 1;
    }

    int start = 0;

    cout << "Welcome to Marc's Magic Adventure!" << endl;

    do {
        cout << "If you are ready, type 1 to Start." << endl;
        cin >> start;

        if (start != 1) {
            cin.clear();                 // recovers if letters were typed
            cin.ignore(1000, '\n');
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (start != 1);

    string playerName;
    cout << "Enter your name: ";
    cin >> playerName;

    Character player = createCharacter(playerName, 100, 50);

    printWithDelay("Loading...");
    int questProgress = loadQuestProgress();
    if (questProgress < 1) {
        startQuest1(player, questProgress);
    } else {
        cout << "QUEST 1 - Goblin Ambush is already complete." << endl;
    }

    return 0;
}
