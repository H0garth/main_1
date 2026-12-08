#include "shop.hpp"

#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include "save.h"
using namespace std;

namespace {

enum class PotionType {
    Health,
    Mana,
    XP
};


class Item {
private:
    int price;
    string name;
    string desc;
    PotionType potionType;

public:
    Item(int itemPrice, string itemName, string description, PotionType type)
        : price(itemPrice), name(itemName), desc(description), potionType(type) {}

    int getPrice() const { return price; }
    const string& getName() const { return name; }
    PotionType getPotionType() const { return potionType; }


    void display() const {
        cout << name << " - " << price << " gold - " << desc << endl;
    }
};

class Shop {
private:
    vector<Item> items;
    Character& player;
    size_t current;

    void buy(const Item& item) {
        if (item.getPrice() > player.gold) {
            cout << "Not enough gold!" << endl;
            return;
        }

        player.gold -= item.getPrice();
        switch (item.getPotionType()) {
            case PotionType::Health: {
                const int previousHp = player.hp;
                player.hp += 50;
                if (player.hp > player.maxHp) {
                    player.hp = player.maxHp;
                }
                cout << "The health potion restores " << player.hp - previousHp
                     << " HP." << endl;
                break;
            }
            case PotionType::Mana: {
                const int previousMp = player.Mp;
                player.Mp += 50;
                if (player.Mp > player.maxMp) {
                    player.Mp = player.maxMp;
                }
                cout << "The mana potion restores " << player.Mp - previousMp
                     << " MP." << endl;
                break;
            }
            case PotionType::XP:
                cout << "The XP potion grants 50 XP." << endl;
                gainXp(player, 50);
                break;
        }

        if (!saveGame(player)) {
            cout << "Purchase saved in memory, but could not save character.txt." << endl;
            return;
        }
        cout << "Transaction successful! You bought and used " << item.getName()
             << "." << endl;
    }

public:
    explicit Shop(Character& character) : player(character), current(0) {}


    void addItem(const Item& item) { items.push_back(item); }

    void run() {
        if (items.empty()) {
            cout << "The shop is empty!" << endl;
            return;
        }

        cout << "Welcome to the Treasures Cabin!" << endl;
        int choice = 0;
        while (true) {
            cout << "\nGold: " << player.gold << "  |  Item " << current + 1
                 << " of " << items.size() << endl;
            items[current].display();
            cout << "(1) <- Previous | (2) Next -> | (3) Buy | (4) Exit" << endl;
            cout << "> ";

            if (!(cin >> choice)) {
                if (cin.eof()) {
                    cout << "Input closed. Leaving the shop." << endl;
                    return;
                }
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Please enter a number 1-4." << endl;
                continue;
            }

            if (choice == 1) {
                current = (current + items.size() - 1) % items.size();
            } else if (choice == 2) {
                current = (current + 1) % items.size();
            } else if (choice == 3) {
                buy(items[current]);
            } else if (choice == 4) {
                cout << "Thanks for visiting!" << endl;
                return;
            } else {
                cout << "Invalid option." << endl;
            }
        }
    }
};

}

void runShop(Character& player) {
    Shop shop(player);
    shop.addItem(Item(50, "Health Potion", "Restores 50 health.", PotionType::Health));
    shop.addItem(Item(50, "Mana Potion", "Restores 50 mana.", PotionType::Mana));
    shop.addItem(Item(50, "XP Potion", "Grants 50 XP.", PotionType::XP));
    shop.run();
}
