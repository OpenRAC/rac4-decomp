#include "common.h"
#include "names/resident_data.h"

extern s32 func_L00_005C88C0(s32);
extern u8 player_progress_short[];

// When the check passes, count a step and raise the level once enough steps have built up.
void func_L01_00591730(s32 arg0) {
    if (func_L00_005C88C0(arg0) != 0) {
        if (player_progress_short[0x1E] + 1 < 20) {
            player_progress_short[0x1F]++;
            if (player_progress_short[0x1F] >= (player_progress_short[0x1E] + 1) >> 1) {
                player_progress_short[0x1E]++;
                player_progress_short[0x1F] = 0;
            }
        }
    }
}
