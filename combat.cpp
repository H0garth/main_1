#include "combat.hpp"
#include "Moves.hpp"
#include <iostream>
#include <vector>
using namespace std;

const int REST_MP = 5;   // MP gained by resting

// A move's damage after the player's multiplier (the decimal part is dropped)
static int moveDamage(const Character& player, const Move& m) {
    if (m.isMagic == 1) {
        return static_cast<int>(m.damage * player.magic_attack);
    }
    return static_cast<int>(m.damage * player.attack);
}

// A move's defence after the player's multiplier
static int moveDefence(const Character& player, const Move& m) {
    return static_cast<int>(m.defense * player.defence);
}

// Returns true if the move was used (so the turn is spent), false if it wasn't
static bool playerUseMove(Character& player, Enemy& enemy, int moveId, int& playerShield) {
    const Move& m = getMove(moveId);

    if (player.Mp < m.cost) {
        cout << "Not enough MP for " << m.name << "!" << endl;
        return false;                      // turn is not spent
    }

    player.Mp -= m.cost;
    cout << player.name << " uses " << m.name << endl;

    if (m.damage > 0) {
        int hpBefore = enemy.hp;
        enemy.takeDamage(moveDamage(player, m));   // the enemy's shield is applied inside
        cout << (hpBefore - enemy.hp) << " damage is dealt." << endl;
    }
    if (m.defense > 0) {
        playerShield = moveDefence(player, m);
        cout << player.name << " braces and will block " << playerShield
             << " damage on the next hit." << endl;
    }
    return true;
}

bool fight(Character& player, Enemy& enemy) {
    int playerShield = 0;

    cout << endl << "A " << enemy.name << " attacks" << endl;

    while (isAlive(player) && enemy.isAlive()) {

        // stat display
        cout << endl;
        cout << player.name << "  HP " << player.hp << "/" << player.maxHp
             << "  MP " << player.Mp << "/" << player.maxMp << endl;
        cout << enemy.name << "  HP " << enemy.hp << endl;

        // move select screen
        cout << endl << "Choose an action:" << endl;
        vector<int> slots = { player.Move_1, player.Move_2, player.Move_3, player.Move_4 };
        for (int i = 0; i < (int)slots.size(); i++) {
            const Move& m = getMove(slots[i]);
            cout << i + 1 << ") " << m.name
                 << " (dmg " << moveDamage(player, m)
                 << ", def " << moveDefence(player, m)
                 << ", cost " << m.cost << ")" << endl;
        }
        cout << "5) Rest (+" << REST_MP << " MP)" << endl;
        cout << "6) Flee" << endl;
        cout << "> ";

        int choice;
        cin >> choice;
        if (!cin) {                        // the player typed letters instead of a number
            if (cin.eof()) {
                cout << "Input closed. Returning to the quest menu." << endl;
                return false;
            }
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;                    // falls into the default case below
        }

        // ---- player's turn ----
        bool turnUsed = false;

        switch (choice) {
            case 1:
            case 2:
            case 3:
            case 4:
                turnUsed = playerUseMove(player, enemy, slots[choice - 1], playerShield);
                break;
            case 5:
                player.Mp += REST_MP;
                if (player.Mp > player.maxMp) {
                    player.Mp = player.maxMp;
                }
                cout << player.name << " rests and recovers MP." << endl;
                turnUsed = true;
                break;
            case 6:
                cout << player.name << " flees from the battle!" << endl;
                return false;
            default:
                cout << "Invalid choice. Try again." << endl;
                break;
        }

        if (!turnUsed) {
            continue;                      // go back to the menu without the enemy acting
        }
        if (!enemy.isAlive()) {
            break;                         // enemy died, skip its turn
        }

        // ---- enemy's turn ----
        int hpBefore = player.hp;
        enemy.takeTurn(player);            // the enemy picks a random move
        int hpLost = hpBefore - player.hp;

        if (hpLost > 0 && playerShield > 0) {
            int blocked = playerShield;
            if (blocked > hpLost) {
                blocked = hpLost;
            }
            player.hp += blocked;          // gives the blocked damage back before any check whether player is alive is done
            cout <<  blocked << " damage blocked." << endl;
        }
        playerShield = 0;                  // resets shield
    }

    if (isAlive(player)) {
        cout << endl << player.name << " defeated " << enemy.name << "!" << endl;
        return true;
    }
    cout << endl << player.name << " has been defeated..." << endl;
    return false;
}