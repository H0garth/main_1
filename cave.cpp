#include "cave.hpp"

#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "Enemy.hpp"
#include "combat.hpp"
#include "save.h"
using namespace std;

void printWithDelay(const string& message);

namespace {

bool saveCaveProgress(const Character& player) {
    if (!saveGame(player)) {
        cout << "Could not save your cave progress." << endl;
        return false;
    }
    return true;
}

void explorePath(Character& player, const string& direction) {
    cout << "You head " << direction << " into the cave." << endl;
    bool changed = false;

    if (randomInt(1, 3) == 1) {
        const vector<string> enemies = {"Cave Goblin", "Giant Bat", "Rock Spider"};
        Enemy enemy(enemies[randomInt(0, static_cast<int>(enemies.size()) - 1)], 25);
        cout << "You encounter a " << enemy.name << "!" << endl;
        changed = true;

        if (!fight(player, enemy)) {
            saveCaveProgress(player);
            if (!isAlive(player)) {
                cout << "You are too badly hurt to continue exploring." << endl;
                return;
            }
            cout << "You escape the enemy and return to the cave entrance." << endl;
            return;
        }

        const int monsterXp = 25;
        cout << "The " << enemy.name << " dropped " << monsterXp << " XP." << endl;
        gainXp(player, monsterXp);
    } else {
        const vector<string> Contdialogues = {
            "The cave is eerily quiet, with only the sound of dripping water.",
            "You walk over loose stones, the ground feeling unstable under your feet.",
            "A ravine opens up ahead, but you find a narrow ledge to cross.",
            "You find an enscription on the wall 'Benny Harvey R.I.P'",
            "You find an enscription on the wall 'I am the one who knocks'",
            "You bend down to tie your shoes.",
            "You notice strange markings on the walls, possibly left by previous adventurers: 'Eat my shorts'",
            };

             cout << Contdialogues[randomInt(0, static_cast<int>(Contdialogues.size()) - 1)] << endl;
    }

    if (randomInt(1, 5) == 1) {
        player.gold += 50;
        changed = true;
        cout << "You find 50 gold!" << endl;
    } else {
        cout << "You don't find any gold." << endl;
    }

    if (randomInt(1, 10) == 1) {
        switch (randomInt(1, 3)) {
            case 1: {
                const int previousHp = player.hp;
                player.hp += 50;
                if (player.hp > player.maxHp) {
                    player.hp = player.maxHp;
                }
                cout << "You find and use a health potion, restoring "
                     << player.hp - previousHp << " HP." << endl;
                break;
            }
            case 2: {
                const int previousMp = player.Mp;
                player.Mp += 50;
                if (player.Mp > player.maxMp) {
                    player.Mp = player.maxMp;
                }
                cout << "You find and use a mana potion, restoring "
                     << player.Mp - previousMp << " MP." << endl;
                break;
            }
            default:
                cout << "You find and use an XP potion, gaining 50 XP." << endl;
                gainXp(player, 50);
                break;
        }
        changed = true;
    } else {
        cout << "You don't find a potion." << endl;
    }

    if (changed) {
        saveCaveProgress(player);
    }
}

}

void runCave(Character& player) {
    const vector<string> entranceDialogues = {
        "You bid farewell to the sunlight and the warmth of the outside world.",
        "The cave entrance is dark and foreboding.",
        "You hear chattering voices and the jittering of sharp teeth.",
        "You hope your fortune is good to you.",
    };
    cout << entranceDialogues[randomInt(0, static_cast<int>(entranceDialogues.size()) - 1)]
         << endl;

    int choice = 0;
    while (true) {
        cout << "\nWhere would you like to go?" << endl
             << "1) Left" << endl
             << "2) Right" << endl
             << "3) Straight" << endl
             << "4) Go back to town" << endl
             << "> ";

        if (!(cin >> choice)) {
            if (cin.eof()) {
                cout << "Input closed. Leaving the cave." << endl;
                return;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a number 1-4." << endl;
            continue;
        }

        if (choice == 1) {
            explorePath(player, "left");
        } else if (choice == 2) {
            explorePath(player, "right");
        } else if (choice == 3) {
            explorePath(player, "straight");
        } else if (choice == 4) {
            cout << "You turn back toward town, leaving the cave behind." << endl;
            printWithDelay("Loading...");
            return;
        } else {
            cout << "Invalid option." << endl;
        }

        if (!isAlive(player)) {
            return;
        }
    }
}