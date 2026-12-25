/* cflags: -mno-split-addresses */
#include "common.h"

extern s32 *func_004A8C68(s32);

/* Returns the player's current weapon id. */
s32 func_004A7DB0(s32 player) {
    return *func_004A8C68(player);
}
