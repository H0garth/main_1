#include <string>
using namespace std;

void startQuest3(Character& player);

void printWithDelay(const string& message) {
    cout << message << endl;
    this_thread::sleep_for(chrono::seconds(5));
}

// ---------- quest 2 progression ----------
void LeftForest(Character& player){
        printWithDelay(player.name + " ventures Left, and follows the light deep within the cave. A lit tourch reveals a stronghold door which appears before " + player.name);
        printWithDelay(player.name + " pushes the door open into the dark room, and takes the torch, tracing it along the walls until they notice some of the stones open their eyes and jump out!");
        printWithDelay("As they make eye contact with " + player.name + ", they prepare to lunge!");
        char retry;
        do {
            retry = 'N';
        printWithDelay("QUEST 2 BATTLE - STONE GOLEMS - START!");
        Enemy Golem = makeGolem();
         if (fight(player, Golem)) {
            // add story stuff here marc
            player.questProgress = 3;
            if (!saveGame(player)) {
                cout << "Could not save quest progress." << endl;
            }
            // gainXp(player, 50);          // quest reward goes here
            cout << "The player gained 125Xp" << endl;
            gainXp(player, 125);          // quest reward goes here
            startQuest3(player);
        }
        else {
            if (!isAlive(player)) {
                cout << "The Golems have proven to be too much for " << player.name << "and they have been defeated." << endl;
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
};

void RightForest(Character& player){
    printWithDelay(player.name + " turns right and follows the path within the forest deeper, and eventually reaches a dead end.");
    printWithDelay(player.name + " walks off the beaten path, when all of a sudden they step into a stone circle. An angry pixie appears!");
    printWithDelay("How dare you step into my territory! she exclaims");
    printWithDelay("You feel the ground shake before you, and her expression descend into rage...");
    
          // Initiate combat with pixie here!
           char retry;
    do {
        retry = 'N';
        cout << "QUEST 2 BATTLE - FURIOUS PIXIE - START!"<< endl;
        Enemy pixie = makePixie();
        if (fight(player, pixie)) {
            // add story stuff here marc
            player.questProgress = 5;
            if (!saveGame(player)) {
                cout << "Could not save quest progress." << endl;
            }
            cout << "The player gained 125Xp" << endl;
            gainXp(player, 125);          // quest reward goes here
            startQuest3(player);
        }
        else {
            if (!isAlive(player)) {
                cout << "The Pixies have proven to be too much for " << player.name << " and they have been defeated." << endl;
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
};


// ---------- quest 3 progression -----------

