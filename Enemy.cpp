#include "Enemy.hpp"
#include <iostream>

Enemy::Enemy(const string& enemyName, int enemyHp) {
    name = enemyName;
    hp = enemyHp;
    buffBonus = 0;
    shield = 0;

    // default moves, change them with setMove()
    setMove(0, "Attack", ATTACK, 4);
    setMove(1, "Defend", DEFEND, 3);
    setMove(2, "Buff self", BUFF, 2);
}

void Enemy::setMove(int slot, const string& moveName, MoveType type, int power) {
    if (slot < 0 || slot > 2) {
        return;                 // ignore bad slots
    }
    moves[slot].name = moveName;
    moves[slot].type = type;
    moves[slot].power = power;
}

void Enemy::useMove(int slot, Character& target) {
    if (slot < 0 || slot > 2) {
        return;
    }

    shield = 0;                 // a previous defend wears off when the enemy acts again
    const EnemyMove& m = moves[slot];

    if (m.type == ATTACK) {
        int dmg = m.power + buffBonus;
        target.hp -= dmg;
        if (target.hp < 0) {
            target.hp = 0;
        }
        cout << name << " uses " << m.name << " and deals " << dmg << " damage!" << endl;
    }
    else if (m.type == DEFEND) {
        shield = m.power;
        cout << name << " uses " << m.name << " and braces for impact!" << endl;
    }
    else if (m.type == BUFF) {
        buffBonus += m.power;
        cout << name << " uses " << m.name << " and grows stronger!" << endl;
    }
}

void Enemy::takeTurn(Character& target) {
    useMove(randomInt(0, 2), target);   // randomInt is declared in rpg.hpp
}

bool Enemy::isAlive() const {
    return hp > 0;
}

void Enemy::takeDamage(int amount) {
    amount -= shield;           // defending blocks some damage
    if (amount < 0) {
        amount = 0;
    }
    hp -= amount;
    if (hp < 0) {
        hp = 0;
    }
}

void Enemy::printStats() const {
    cout << "=== " << name << " ===" << endl
         << "HP:   " << hp << endl
         << "Buff: +" << buffBonus << endl;
}
Enemy makeGoblin() {
    Enemy goblin("Goblin", 25);
    goblin.setMove(0, "Slash", ATTACK, 5);
    goblin.setMove(1, "Defend", DEFEND, 3);
    goblin.setMove(2, "Buff self", BUFF, 2);
    return goblin;
}

 Enemy makeGolem(){
    Enemy Golem("Golem", 40);
    Golem.setMove(0, "SMASH", ATTACK, 10);
    Golem.setMove(1, "Harden", DEFEND, 5);
    Golem.setMove(2, "Buff self", BUFF, 3);
    return Golem;
 }