#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void timed_vanish_start(u8 *);
extern f32 angle_add_pal(f32, f32);
extern void timed_vanish_place_parts(u8 *);
extern s32 linked_mobys_all_done(u8 *);
extern void shot_explosion_spawn(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern void moby_delete_pal(u8 *);

// Per-frame update: sets the moby up in state 0, turns +0xF8 by 0.005235988 a frame,
// then state 1 waits for `linked_mobys_all_done` and goes to 2; state 2 counts +0x6A up to
// vars+0x80 * 50 frames and goes to 3; state 3 counts to vars+0x84 * 50 frames and
// calls `moby_delete_pal`. The * 50 may be seconds at 50 Hz.
void timed_vanish_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (moby[0x20] == 0) {
        timed_vanish_start(moby);
    }
    *(f32 *)(moby + 0xF8) = angle_add_pal(*(f32 *)(moby + 0xF8), 0.005235988f);
    timed_vanish_place_parts(moby);
    switch (moby[0x20]) {
    case 1:
        if (linked_mobys_all_done(moby) != 0) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        (*(u16 *)(moby + 0x6A))++;
        if (*(u16 *)(moby + 0x6A) >= (s32)(*(s32 *)(vars + 0x80) * 50.0f)) {
            shot_explosion_spawn(moby);
            moby[0x31] = 0;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 1;
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        (*(u16 *)(moby + 0x6A))++;
        if (*(u16 *)(moby + 0x6A) >= (s32)(*(s32 *)(vars + 0x84) * 50.0f)) {
            moby_delete_pal(moby);
        }
        break;
    }
}
