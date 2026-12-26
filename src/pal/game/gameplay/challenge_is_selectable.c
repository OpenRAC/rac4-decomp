#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Slot {
    u8 pad0[8];
    u8 x8;
    u8 x9;
    u8 padA[2];
} Slot;

typedef struct Lvl {
    Slot s[64];
    u8 x300;
    u8 pad301[3];
} Lvl;

typedef struct Inf {
    u8 pad0[0x14];
    s32 x14;
} Inf;

extern Lvl level_progress[];

extern s32 challenge_id_get(s32 a, s32 b);
extern Inf *challenge_def_get(s32 a);

/* Returns whether challenge arg1 of level arg0 can be chosen. On levels 1 and 21 only the last
   of the unfinished type-0 ones of the first eight qualifies; elsewhere it needs to be completed
   before, have type nonzero, or have the level's flag bit 3. */
s32 challenge_is_selectable(s32 lvl, s32 m)
{
    Slot *s = (Slot *)(m * 12 + (lvl - 1) % 20 * 0x304 + (u8 *)level_progress);
    s32 f = s->x8;
    s32 i;
    s32 g;

    if (!(f & 1)) {
        return 0;
    }
    if (lvl == 1 || lvl == 0x15) {
        if (m >= 8) {
            return 0;
        }
        if (!((f >> 1) & 1) && m != 0) {
            return 0;
        }
        if (challenge_def_get(challenge_id_get(lvl, m))->x14 != 0) {
            return 0;
        }
        for (i = 0; i < 8; i++) {
            f = ((Slot *)((lvl - 1) % 20 * 0x304 + i * 12 + (u8 *)level_progress))->x8;
            if ((f >> 1) & 1) {
                if (challenge_def_get(challenge_id_get(lvl, i))->x14 == 0 && m < i) {
                    return 0;
                }
            }
        }
        return 1;
    }
    g = ((Lvl *)((lvl - 1) % 20 * 0x304 + (u8 *)level_progress))->x300;
    if ((g >> 3) & 1) {
        return 1;
    }
    if (challenge_def_get(challenge_id_get(lvl, m))->x14 != 0) {
        return 1;
    }
    if (s->x9 != 0) {
        return 0;
    }
    return 1;
}
