#pragma once
#include "rpg.hpp"
#include "Enemy.hpp"

// Fights until someone is dead or the player flees.
// Returns true if the player won, false otherwise.
bool fight(Character& player, Enemy& enemy);