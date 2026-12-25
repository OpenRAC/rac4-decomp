#include "common.h"

typedef struct { char _p0[0x28]; s32 n; s32 f2C[10]; } E;
extern E D_002F32B8[];
void func_00497EB8(s32, s32);
/* Returns a player to the previous UI mode in the history, if any. */
void func_00498048(s32 player) {
    if (D_002F32B8[player].n > 0) {
        D_002F32B8[player].n--;
        func_00497EB8(player, D_002F32B8[player].f2C[D_002F32B8[player].n]);
    }
}
