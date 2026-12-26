#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_00414F48(void *, s32, s32, s32);
extern void moby_delete(s32);
extern u8 camera_states_short[];

/* Creates or removes the extra moby in a player's camera slot, depending on whether the halfword
   at 0x86 of the camera mode is zero. */
void func_0043A908(s32 player, void *mode) {
    s32 off = player * 0x470;
    u8 *slot = camera_states_short + off;
    s32 moby;

    if (*(s16 *)((u8 *)mode + 0x86) == 0) {
        if (*(s32 *)(slot + 0xC4) == 0) {
            *(s32 *)(slot + 0xC4) = func_00414F48(camera_states_short + off - 0x60, player, off, player);
        }
    } else {
        moby = *(s32 *)(slot + 0xC4);
        if (moby != 0) {
            moby_delete(moby);
            *(s32 *)(slot + 0xC4) = 0;
        }
    }
}
