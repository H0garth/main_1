#include <string>
using namespace std;


void printWithDelay(const string& message) {
    cout << message << endl;
    this_thread::sleep_for(chrono::seconds(5));
}

// ---------- quest 2 progression ----------
void LeftForest(Character& player){
        printWithDelay(player.name + " ventures Left, and follows the light deep within the cave. A lit tourch reveals a stronghold door which appears before " + player.name);
        printWithDelay(player.name + " pushes the door open into the dark room, and takes the torch, tracing it along the walls until they notice some of the stones open their eyes and jump out!");
        printWithDelay("As they make eye contact with " + player.name + ", they prepare to lunge!");
        printWithDelay("QUEST 2 BATTLE - STONE GOLEMS - START!");
        // initiate combat with stone golems here!
};

void RightForest(Character& player){
    printWithDelay(player.name + " turns right and follows the path within the forest deeper, and eventually reaches a dead end.");
    printWithDelay(player.name + " walks off the beaten path, when all of a sudden they step into a stone circle. An angry pixie appears!");
    printWithDelay("How dare you step into my territory! she exclaims");
    printWithDelay("You feel the ground shake before you, and her expression descend into rage...");
    printWithDelay("QUEST 2 BATTLE - FURIOUS PIXIE - START!");
          // Initiate combat with pixie here!
};

// ---------- quest 3 progression -----------

