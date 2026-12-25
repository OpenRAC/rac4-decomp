#include "common.h"
#include "names/resident_data.h"

extern s32 game_difficulty;

void func_L01_0064EEA8();                              /* extern */

/* Runs the difficulty factor routine with the difficulty level capped at the argument, then
   restores it. */
void func_L01_0064EF90(s32 max_difficulty) {
    s32 saved_difficulty;

    saved_difficulty = game_difficulty;
    if (max_difficulty < saved_difficulty) {
        game_difficulty = max_difficulty;
    }
    func_L01_0064EEA8();
    game_difficulty = saved_difficulty;
}
