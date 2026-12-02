#pragma once

#include <string>
#include "rpg.hpp"

using namespace std;

bool saveGame(const Character& character, const string& filename = "save.txt");
bool loadGame(Character& character, const string& filename = "save.txt");