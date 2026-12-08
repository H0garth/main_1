#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Item {
private:
    int price;
    string name;
    string desc;

public:
    Item() : price(0), name("Unknown"), desc("???") {}
    Item(int p, string n, string d) : price(p), name(n), desc(d) {}

    int getPrice() const { return price; }
    string getName() const { return name; }

    void display() const {
        cout << name << " - " << price << " gold - " << desc << endl;
    }
};

class Shop {
private:
    vector<Item> items;
    int wallet;
    int current;   // index of the item being viewed

    bool buy(const Item& item) {
        if (item.getPrice() > wallet) {
            cout << "Not enough gold!" << endl;
            return false;
        }
        wallet -= item.getPrice();
        cout << "Transaction Successful! You bought " << item.getName() << "." << endl;
        return true;
    }

public:
    Shop(int startingGold) : wallet(startingGold), current(0) {}

    void addItem(const Item& item) { items.push_back(item); }

    void run() {
        if (items.empty()) {
            cout << "The shop is empty!" << endl;
            return;
        }

        cout << "Welcome to the Treasures Cabin!" << endl;

        int choice = 0;
        while (true) {
            cout << "\nGold: " << wallet << "  |  Item " << current + 1
                 << " of " << items.size() << endl;
            items[current].display();
            cout << "(1) <- Previous | (2) Next -> | (3) Buy | (4) Exit" << endl;
            cout << "> ";

            if (!(cin >> choice)) {          // bad input (letters etc.)
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Please enter a number 1-4." << endl;
                continue;
            }

            if (choice == 1) {
                // wrap around to the last item
                current = (current - 1 + items.size()) % items.size();
            } else if (choice == 2) {
                current = (current + 1) % items.size();
            } else if (choice == 3) {
                buy(items[current]);
            } else if (choice == 4) {
                cout << "Thanks for visiting!" << endl;
                quest3continue();
            } else {
                cout << "Invalid option." << endl;
            }
        }
    }
};

int main() {
    return 0;
}

