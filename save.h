#pragma once

#include <string>
#include "rpg.hpp"

using namespace std;

bool saveGame(const Character& character, const string& filename = "character.txt");
bool loadGame(Character& character, const string& filename = "character.txt");