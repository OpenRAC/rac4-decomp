#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct { char _p0[0x98]; s32 f98; char _p9C[0x1C]; } Type2;
extern s32 recent_weapons[][3];
extern s32 D_00222110[2];
extern Type2 D_00308208[];
extern s32 func_00506BB8(void);
extern void copy_aligned(void *, void *, s32);
extern s32 func_004FF9B8(void *, s32, s32, s32);

/* Shuffles the first n words of the current player's row by random picks, then flags the other player's record. */
void func_004A8E60(s32 n, s32 seed) {
    s32 buf[4];
    s32 i;
    s32 idx;

    i = 0;
    idx = func_00506BB8();
    copy_aligned(buf, recent_weapons[idx], n << 2);
    for (; i < n; i++) {
        recent_weapons[idx][i] = buf[func_004FF9B8(D_00222110, i + seed, 0, n - 1)];
    }
    D_00308208[idx == 0].f98 |= 1;
}
