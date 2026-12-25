/* cflags: -mno-split-addresses */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/weapons/hero_held_moby_set_drawn.c, with the US names. */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_state[];

/* Sets whether a held object is drawn: it is hidden while its byte at +0x54 is under 3, while
   the player carries something, or when the game state is 2, and drawn otherwise. */
void hero_held_moby_set_drawn(void *hero, void *moby) {
    if ((u8) (*(u8 *)((s8 *)(moby) + (0x54))) < 3U) {

        (*(s8 *)((s8 *)(moby) + (0x31))) = 0;
        (*(u16 *)((s8 *)(moby) + (0x34))) = (u16) ((*(u16 *)((s8 *)(moby) + (0x34))) | 1);
        return;
    }
    if ((*(s32 *)((s8 *)(hero) + (0x2EE8))) != 0) {

        (*(s8 *)((s8 *)(moby) + (0x31))) = 0;
        (*(u16 *)((s8 *)(moby) + (0x34))) = (u16) ((*(u16 *)((s8 *)(moby) + (0x34))) | 1);
        return;
    }
    if (game_state[0] != 2) {
        (*(s8 *)((s8 *)(moby) + (0x31))) = 1;
        (*(u16 *)((s8 *)(moby) + (0x34))) = (u16) ((*(u16 *)((s8 *)(moby) + (0x34))) & 0xFFFE);
        return;
    }
    (*(s8 *)((s8 *)(moby) + (0x31))) = 0;
    (*(u16 *)((s8 *)(moby) + (0x34))) = (u16) ((*(u16 *)((s8 *)(moby) + (0x34))) | 1);
}
