#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_0053CC88(void *arg0);
extern s32 is_online_game;

/* Returns 1 when the moby belongs to a living vehicle in multiplayer and its flags at +0xBE do
   not exclude the given side (0 or 1); else 0. */
s32 vehicle_moby_is_targetable_by_team(void *moby, s32 side) {
    u8 flags;
    void *vehicle;

    if (*(s32 *)((u8 *)moby + 0x98) == 0) {
        return 0;
    }
    vehicle = (void *)func_0053CC88(moby);
    if (vehicle == NULL) {
        goto ret0;
    }
    if (*(f32 *)((u8 *)vehicle + 0x2E8) <= 0.0f) {
        goto ret0;
    }
    if (is_online_game != 1) {
        goto ret0;
    }
    flags = *((u8 *)moby + 0xBE);
    if (flags & 0x18) {
        if (flags & 8) {
            if (side == is_online_game) {
                goto ret0;
            }
        }
        if (flags & 0x10) {
            if (side == 0) {
                goto ret0;
            }
        }
    }
    return 1;
ret0:
    return 0;
}
