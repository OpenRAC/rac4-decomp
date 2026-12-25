#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x26E4];
    u8 *unk26E4;
} Type1;

extern void *local_hero_get(s32 arg0);
extern s32 rand_int(s32 a0, s32 a1);
extern s32 func_00548DA0(u8 *a0, s32 a1);

/* Starting at the offset `rand_int`(0, 20) returns, scan the 20 slots modulo 20 and return the
   first one not in the skip list for which func_00548DA0 is nonzero; zero when none is. */
s32 func_L01_004B1B58(void)
{
    Type1 *player = local_hero_get(0);
    s32 start = rand_int(0, 20);
    s32 i;
    s32 slot;

    for (i = 0; i < 20; i++) {
        slot = (i + start) % 20;
        switch (slot) {
        case 0:
        case 1:
        case 8:
        case 11:
        case 12:
        case 13:
        case 14:
        case 16:
        case 17:
        case 18:
        case 19:
            continue;
        }
        if (func_00548DA0(player->unk26E4, slot) != 0) {
            return slot;
        }
    }
    return 0;
}
