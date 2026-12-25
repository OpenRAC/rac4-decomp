#include "common.h"
#include "names/resident_data.h"

extern s32 game_difficulty;
extern s32 D_0021DD28;

// Copies one global into another
void func_L00_005DB6B8(void) {
    D_0021DD28 = game_difficulty;
}
