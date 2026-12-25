#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    u8 fC;
    u8 padD[3];
} Slot;

extern s32 game_state;
extern Slot D_2F3750[];

// Picks the free slot (of 32) with the smallest f8 that holds the blocks needed for size, marks it used and returns it.
Slot *func_00499320(s32 size, s32 flag) {
    s32 n = (size - 1) / 0x4C00 + 1;
    Slot *best = 0;
    s32 mode = game_state;
    s32 i;

    for (i = 0; i < 32; i++) {
        if (D_2F3750[i].f0 != 0) {
            continue;
        }
        if (D_2F3750[i].f8 < n) {
            continue;
        }
        if ((mode != 3 || flag == 0) && D_2F3750[i].fC != 0) {
            continue;
        }
        if (best == 0 || D_2F3750[i].f8 < best->f8) {
            best = &D_2F3750[i];
        }
    }
    if (best != 0) {
        best->f0 = 1;
    }
    return best;
}
