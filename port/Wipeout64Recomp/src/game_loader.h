#pragma once
#include <string>
#include "w64_game_api.h"

// Laduje modul gry (wipeout64_game.dll / libwipeout64_game.so) lezacy obok programu. Zwraca nullptr + komunikat w `err`.
const W64GameInfo* w64_load_game_module(std::string& err);
const W64GameInfo* w64_game();   // po udanym zaladowaniu
