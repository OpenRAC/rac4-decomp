#include "common.h"

extern s32 D_2F32B8[];

/* Returns the current UI mode of a player. */
s32 func_00497958(s32 player) {
    return *(s32 *)((char *)D_2F32B8 + (player * 0x54));
}
