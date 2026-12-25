#include "common.h"

extern s32 D_308108_[];
#define D_308108 (D_308108_[0])

/* Returns whether the player's quick select state is not 2. */
s32 func_004A7C08(s32 player) {
    return *(s32 *)((char *)&D_308108 + (player * 0xB8)) != 2;
}
