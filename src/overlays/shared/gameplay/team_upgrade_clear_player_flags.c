#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern void *hero_list[];

/* For every hero on the given team, clears that hero's byte in one of three per-player arrays of
   the moby's pvars (at +8, +0x12 or +0x1C, picked by the last argument). */
void team_upgrade_clear_player_flags(u8 *moby, s32 team, s32 which) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u8 *base8 = pvars + 8;
    u8 *base12 = pvars + 0x12;
    u8 *base1C = pvars + 0x1C;
    void **hero_slot = hero_list;
    u8 *hero = hero_list[0];
    u8 *flag;
    s32 count = 0;

    do {
        if (hero != 0 && *(s32 *)(hero + 0x2F14) == team) {
            switch (which) {
            case 1:
                flag = base8 + *(s32 *)(hero + 0x2F10);
                goto clear;
            case 2:
                flag = base12 + *(s32 *)(hero + 0x2F10);
                goto clear;
            case 3:
                flag = base1C + *(s32 *)(hero + 0x2F10);
clear:
                *flag = 0;
            }
        }
        hero_slot++;
        count++;
        hero = *hero_slot;
    } while (count < 10);
}
