#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 rand_range(f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void hero_find_moby_owner(void *, u8 **);
extern void tether_beam_init_records(void *);

/* Sets up a beam moby: finds the player that holds it, resets its target data, sets up its four
   beam records and gives each strand a random width. */
void tether_beam_init(void *moby) {
    u8 *player;
    s32 *vars = *(s32 **)((u8 *)moby + 0xAC);
    f32 *widths;
    s32 i;
    *((u8 *)moby + 0x30) = 0xFF;
    player = 0;
    hero_find_moby_owner(moby, &player);
    vars[0] = -1;
    if (player != 0) {
        vars[0] = *(s32 *)(player + 0x2F10);
    }
    tether_beam_init_records(moby);
    *((u8 *)moby + 0xBE) &= 0xFB;
    *(s16 *)((u8 *)vars + 8) = -1;
    *((u8 *)vars + 0x12) = 0;
    *((u8 *)vars + 0x13) = 0;
    *(s16 *)((u8 *)vars + 0x10) = 0;
    vars[1] = 0;
    if (player != 0) {
        *(u16 *)((u8 *)moby + 0x74) |= 2;
    } else if (vars[3] != 0) {
        *(u16 *)((u8 *)moby + 0x74) |= 1;
    }
    widths = (f32 *)(vars + 9);
    i = 3;
    do {
        i--;
        *widths = rand_range(0.01f, 0.03f);
        widths++;
    } while (i >= 0);
    moby_set_state(moby, 1, -1);
}
