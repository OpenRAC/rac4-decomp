#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[3];
} Type1;

extern Type1 level_progress[];

static inline s32 flagBit(s32 flags, s32 bit)
{
    return (flags >> bit) & 1;
}

// Maps a0 (0..4) to 1..5, then returns the index of the last of the first 7
// entries of `level_progress` whose byte +8 has bit 1 set, or that mapped value.
s32 cup_get_start_challenge(u32 a) {
    s32 r;
    s32 i;

    r = 1;
    switch (a) {
    case 0:
        r = 1;
        break;
    case 1:
        r = 2;
        break;
    case 2:
        r = 3;
        break;
    case 3:
        r = 4;
        break;
    case 4:
        r = 5;
        break;
    }
    for (i = 0; i < 7; i++) {
        if (flagBit(level_progress[i].f8, 1)) {
            r = i;
        }
    }
    return r;
}
