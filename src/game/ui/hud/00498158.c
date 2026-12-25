/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game_data.h"

extern u8 func_00498100(s32 arg0);
extern s32 func_00498120();
extern s32 is_online_game;
extern s32 D_0021EDD8;

/* Returns 0 only in mode 0 split play (D_0021EDD8 is 1) when the other player's func_00498120
   value equals arg1 (for value 2, only if that player's byte at 0x1C is also clear); otherwise
   1. */
s32 func_00498158(s32 player, s32 arg1) {
    s32 other_player;
    s32 result;

    if (is_online_game != 0) {
        return 1;
    }
    if (D_0021EDD8 != 1) {
        return 1;
    }
    if (arg1 == 0xE) {
        return 1;
    }
    other_player = player == 0;
    result = 0;
    if (func_00498120(other_player) != arg1 || (arg1 == 2 && func_00498100(other_player) != 0)) {
        result = 1;
    }
    return result;
}
