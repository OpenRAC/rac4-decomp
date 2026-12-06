#include "common.h"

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

extern Lvl D_001F8878[];

extern s32 func_0054C070(s32 a, s32 b);
extern Inf *func_0054BF00(s32 a);

// Returns 1 if entry m of level lvl can be chosen. Its slot needs bit 0.
// In levels 1 and 0x15, m must be below 8, have bit 1 (unless m is 0), have
// x14 clear in its info, and no later entry may have bit 1 with x14 clear.
// In other levels it is enough that the level has bit 3, the info has x14
// set, or the slot's x9 is clear.
s32 func_0046B380(s32 lvl, s32 m)
{
    Slot *s = (Slot *)(m * 12 + (lvl - 1) % 20 * 0x304 + (u8 *)D_001F8878);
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
        if (func_0054BF00(func_0054C070(lvl, m))->x14 != 0) {
            return 0;
        }
        for (i = 0; i < 8; i++) {
            f = ((Slot *)((lvl - 1) % 20 * 0x304 + i * 12 + (u8 *)D_001F8878))->x8;
            if ((f >> 1) & 1) {
                if (func_0054BF00(func_0054C070(lvl, i))->x14 == 0 && m < i) {
                    return 0;
                }
            }
        }
        return 1;
    }
    g = ((Lvl *)((lvl - 1) % 20 * 0x304 + (u8 *)D_001F8878))->x300;
    if ((g >> 3) & 1) {
        return 1;
    }
    if (func_0054BF00(func_0054C070(lvl, m))->x14 != 0) {
        return 1;
    }
    if (s->x9 != 0) {
        return 0;
    }
    return 1;
}
