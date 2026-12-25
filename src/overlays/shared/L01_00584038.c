#include "common.h"
#include "names/resident_data.h"

extern s32 game_difficulty;

extern s32 D_0021DD28;

/* Copies the difficulty to D_0021DD28. */
void func_L01_00584038(void) {
    D_0021DD28 = game_difficulty;
}
