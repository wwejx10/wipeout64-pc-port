// Wymuszane (-include) przy kompilacji modulu gry: aspMain korzysta ze stanu RSP, ktory w silniku jest globalny
// (librecomp: dmem, rspReciprocals, rspInverseSquareRoots). Modul ma wlasne kopie, synchronizowane z silnikiem
// na czas zadania audio (patrz w64_game_module.cpp).
#pragma once
#define dmem w64_game_dmem
#define rspReciprocals w64_game_recip
#define rspInverseSquareRoots w64_game_isqrt
