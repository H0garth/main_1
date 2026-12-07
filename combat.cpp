#include "combat.hpp"
#include "Moves.hpp"
#include <iostream>
using namespace std;

const int REST_MP = 5;   // MP gained by resting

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
        enemy.takeDamage(m.damage);        // the enemy's shield is applied inside
        cout << (hpBefore - enemy.hp) << " damage is dealt." << endl;
    }
    if (m.defense > 0) {
        playerShield = m.defense;
        cout << player.name << " braces and will block " << m.defense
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
        cout << "1) " << getMove(player.Move_1).name
             << " (dmg " << getMove(player.Move_1).damage
             << ", def " << getMove(player.Move_1).defense
             << ", cost " << getMove(player.Move_1).cost << ")" << endl;
        cout << "2) " << getMove(player.Move_2).name
             << " (dmg " << getMove(player.Move_2).damage
             << ", def " << getMove(player.Move_2).defense
             << ", cost " << getMove(player.Move_2).cost << ")" << endl;
        cout << "3) " << getMove(player.Move_3).name
             << " (dmg " << getMove(player.Move_3).damage
             << ", def " << getMove(player.Move_3).defense
             << ", cost " << getMove(player.Move_3).cost << ")" << endl;
        cout << "4) " << getMove(player.Move_4).name
             << " (dmg " << getMove(player.Move_4).damage
             << ", def " << getMove(player.Move_4).defense
             << ", cost " << getMove(player.Move_4).cost << ")" << endl;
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
                turnUsed = playerUseMove(player, enemy, player.Move_1, playerShield);
                break;
            case 2:
                turnUsed = playerUseMove(player, enemy, player.Move_2, playerShield);
                break;
            case 3:
                turnUsed = playerUseMove(player, enemy, player.Move_3, playerShield);
                break;
            case 4:
                turnUsed = playerUseMove(player, enemy, player.Move_4, playerShield);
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
            player.hp += blocked;          // gives the blocked damage back before any check weather player is alive is done
            cout <<  blocked << " damage blocked." << endl;
        }
        playerShield = 0;                  // resets sheild
    }

    if (isAlive(player)) {
        cout << endl << player.name << " defeated " << enemy.name << "!" << endl;
        return true;
    }
    cout << endl << player.name << " has been defeated..." << endl;
    return false;
}