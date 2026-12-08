#include <iostream>
#include <random>
#include <chrono>
#include <thread>
#include <fstream>
#include <filesystem>
#include <limits>
#include <vector>
#include "rpg.hpp"
#include "Moves.hpp"
#include "Enemy.hpp"
#include "combat.hpp"
#include "save.h"
#include "shop.hpp"
#include "cave.hpp"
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
    c.gold = 0;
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
         << "Gold:  " << c.gold << endl;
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

void finishQuest3(Character& player);

void town(Character& player) {
    const vector<string> dialogues = {
    "The town square is full of people going about their business.",
        "A big windmill looms over the town, adorned with lovely flowers at its base.",
        "You hear music coming from the inn and laughter from the public house.",
        "You see a chimpanzee in a cage with the sign 'Magic Chimp' above it. You wonder why a chimpanzee is in a fantasy game.",
        "A wise old man approaches you 'You, listen closely, look at my hands.' he stretches out his palms to show two pill shaped objects, one red one blue. He eats both and smiles at you. 'I love sweets.' ",
        "A balding man comes over to you and says, 'I was on my way down here, I stopped at a treasure store. I’m waiting in line to pay and the guy in front of me puts down a dozen newt eyes, two big bags of frog toes, one of those cheap-o one-gallon bottles of the generic brand hemlock and a nasty rotting dragon eyelid. He turns to the clerk and says to him 'my girlfriend just had an operation; she can only eat certain things.' I look at him and I go 'yeah right, what did she have a cauldron transplant?' ' he waits for you to laugh, but you don't. ",
        "A man comes over to you while you're checking out the town. He shows you a little parchment paper he's been writing on 'this is the king of the trolls, his name is ZugZug'. He gives you a big grin. His caretaker swiftly takes him away from you. 'Come along now, Jesse.' She then turns to you: 'He's gone senile' She says, 'He just turned 25'.",
        "You enter the tavern and meet a man with a beard. He has a cage with a skinny, pale man inside. He says 'This here is my baby brother, I'm takin' him up t' Californy and chargin' folks a nickel to look at 'im.'. Does California exist in this world?",
        "You trip and fall on the cobblestone. Everyone thinks you're a loser.",
        "The sun is shining beautifully through the trees.",
        "You walk down the Wizard's Alley and see the young apprentices smoking pipes behind the shops. You wonder if they are allowed to do that. Just then their headmaster appears and shoots a fireball at them. They scatter and run away. You do too.",
    };

    // Deal from a shuffled set so every town description is used equally
    // before a new cycle begins.
    vector<int> remainingDialogues;
    for (int i = 0; i < static_cast<int>(dialogues.size()); ++i) {
        remainingDialogues.push_back(i);
    }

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
            cout << "You look around town." << endl;
            cout << dialogues[randomInt(0, static_cast<int>(dialogues.size()) - 1)]
                 << endl;
        } else if (choice == 3) {
            runCave(player);
        } else if (choice == 4) {
            finishQuest3(player);
            return;
        } else {
            cout << "Invalid option." << endl;
        }
    }
}

// ---------- quests ----------

void finale(Character& player){
    printWithDelay("The life has been taken from the MOON and " + player.name + " has emerged victorious.");
    printWithDelay("The Moon crumbles into trillions of fragments that scatter around space.");
    printWithDelay(player.name + " holds their breath and eventually loses consciousness...");
    printWithDelay("Zzz...");
    printWithDelay("Wake up!");
    printWithDelay("It's time to go to your Analogue Electronics Lab!");
    printWithDelay("The End! Thank you for playing!");
}

void startQuest5(Character& player){
    printWithDelay("The life has been taken from the CLOUD QUEEN and " + player.name + " has emerged victorious.");
    printWithDelay("The entire cloud kingdom shakes and crumbles! " + player.name + " braces for impact!" );
    printWithDelay("Before they reach the ground, they suddenly slow down and float in place...");
    printWithDelay("The Earth has disappeared! ");
    printWithDelay("A white light flashes across the entire universe...");
    printWithDelay("The moon has come to life...." );
    printWithDelay("Y o u  a r e  f a r  t o o  w e a k  f o r   m e ! ");

       char retry;
        do {
            retry = 'N';
        printWithDelay("QUEST 5 - FINAL BATTLE - CLOUD QUEEN - START!");
        Enemy Moon = makeMoon();
         if (fight(player, Moon)) {
            gainXp(player, 1000);
            player.questProgress = 5;
            if (!saveGame(player)) {
                cout << "Could not save quest progress." << endl;
            }
            // gainXp(player, 50);          // quest reward goes here
            cout << "The player gained 1000Xp" << endl;
           
            finale(player); // start finale
        }
        else {
            if (!isAlive(player)) {
                cout << "The Moon has been proven to be too much for " << player.name << "and they have been defeated." << endl;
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

void startQuest4(Character& player){
    printWithDelay("The life has been taken from the CLOUD KNIGHT and " + player.name + " has emerged victorious.");
    printWithDelay("The clouds still call out your name. Continue forward brave traveller!");
    printWithDelay("QUEST 3 - CLOUD KNIGHT BATTLE COMPLETE");
    printWithDelay(player.name + " climbs up the mountains of cloud and down through the valleys of... more cloud...");
    printWithDelay("A castle appears.....");
    printWithDelay("Suddenly, the archway opens and a large figure rushes out towards " + player.name + "!!!!" );
    printWithDelay("'My strongest knight has fallen to you! Let us see what you are made of!'");

    char retry;
        do {
            retry = 'N';
        printWithDelay("QUEST 4 BATTLE - CLOUD QUEEN - START!");
        Enemy Queen = makeQueen();
         if (fight(player, Queen)) {
            gainXp(player, 500);
            startQuest5(player); // start quest 4
            player.questProgress = 5;
            if (!saveGame(player)) {
                cout << "Could not save quest progress." << endl;
            }
            // gainXp(player, 50);          // quest reward goes here
            cout << "The player gained 500Xp" << endl;
            gainXp(player, 500);          // quest reward goes here
           
            startQuest5(player); // start quest 4
        }
        else {
            if (!isAlive(player)) {
                cout << "The Queen has been proven to be too much for " << player.name << "and they have been defeated." << endl;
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


void finishQuest3(Character& player){
    //transport them back into the quest after the player has finishsed visiting the town.
    printWithDelay("After exiting the shop, " + player.name + " realises they have been transported high up in the clouds");
    printWithDelay("A cold wind suddenly catches " + player.name + " as they search for an exit off the sky island.");
    printWithDelay("An enemy appears out of the thick cloud, and they prepare to attack!");

        char retry;
        do {
            retry = 'N';
        printWithDelay("QUEST 3 BATTLE - CLOUD KNIGHT - START!");
        Enemy Knight = makeKnight();
         if (fight(player, Knight)) {
            gainXp(player, 250);
            startQuest4(player); // start quest 4
            player.questProgress = 4;
            if (!saveGame(player)) {
                cout << "Could not save quest progress." << endl;
            }
            // gainXp(player, 50);          // quest reward goes here
            cout << "The player gained 250Xp" << endl;
            gainXp(player, 250);          // quest reward goes here
           
            startQuest4(player); // start quest 4

        }
        else {
            if (!isAlive(player)) {
                cout << "The Knight has been proven to be too much for " << player.name << "and they have been defeated." << endl;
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

void startQuest3(Character& player){
    printWithDelay("The life has been taken from the foe and " + player.name + " has emerged victorious.");
    printWithDelay("The forest still calls out your name. Continue forward brave traveller!");
    printWithDelay("QUEST 2 - {PIXIE/GOLEM} BATTLE COMPLETE");
    printWithDelay("NAME finds a portal appearing below their feet, sucking them in through a vortex of time! ");
    town(player);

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