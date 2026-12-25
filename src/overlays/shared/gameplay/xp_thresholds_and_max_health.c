#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s16 f0;
    s16 f2;
} Type1;

extern s32 func_L00_005C88C0(s32);
extern Type1 xp_level_table[];
extern s32 D_171B40[];

/* Walks the experience table up to the player's total and gives the last threshold passed, the
   next one, and a second total that starts at 9 and grows with each level (the caller uses it as
   maximum health). */
void xp_thresholds_and_max_health(s32 player, s32 *passed_xp, s32 *next_xp, s32 *max_health) {
    s32 raised_cap;
    s32 level_count;
    s32 i;

    raised_cap = func_L00_005C88C0(player);
    *passed_xp = 0;
    level_count = 0x5A;
    if (raised_cap != 0) {
        level_count = 0x3DE;
    }
    *next_xp = 0;
    *max_health = 9;

    for (i = 0; i < level_count; i++) {
        if (i < 0x28) {
            *next_xp += xp_level_table[i].f0;
            *max_health += xp_level_table[i].f2;
        } else {
            if (i < 0x5A) {
                s32 d1 = i - 0x28;
                s32 inc1;
                d1 = (d1 << 5) + (d1 << 3);
                inc1 = d1 + 0xBB8;
                *next_xp += inc1;
            } else {
                s32 d2 = i - 0x5A;
                s32 inc2;
                d2 = ((d2 << 6) + (d2 << 5)) + (d2 << 2);
                inc2 = d2 + 0x1388;
                *next_xp += inc2;
            }
            *max_health += 1;
        }

        if (D_171B40[2] < *next_xp) {
            return;
        }
        *passed_xp = *next_xp;
    }
    *max_health += 1;
}
