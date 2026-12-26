#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void wave_spawner_init_l05(u8 *);
extern void func_00474368(u8 *, s32, s32);
extern s32 timer_tick_pal(s32 *);
extern void wave_spawner_set_height_l05(u8 *);
extern void sound_play_moby_pal(s32, s32, u8 *);

// Two-way mover driven by the byte at vars+0x18, like `rail_piece_extend_update` but timed: state 0 sets
// it up; state 1 waits for 0 (and clears +0x2D when the level is 0 and +0x2C is 0) and goes to 3;
// state 2 waits for 1 and goes to 4; state 3 raises the level at vars+0x10 by 0.036 each time the
// timer at vars+0x28 runs out, up to 1.0 (then state 2), or goes to 4 when the byte is 1; state 4
// lowers it to 0 (then state 1), or goes to 3 when the byte is 0. Entering state 3 calls
// `sound_play_moby_pal`(1, 0).
void wave_spawner_lift_update_l05(u8 *moby) {
    u8 old = moby[0x20];
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 first;

    switch (old) {
    case 0:
        wave_spawner_init_l05(moby);
        break;
    case 1:
        if (*(f32 *)(vars + 0x10) <= 0.0f && vars[0x2C] == 0) {
            vars[0x2D] = 0;
        }
        if (vars[0x18] == 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 2:
        if (vars[0x18] == 1) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 3:
        if (vars[0x18] == 1) {
            func_00474368(moby, 4, -1);
        } else {
            if (timer_tick_pal((s32 *)(vars + 0x28)) != 0) {
                *(f32 *)(vars + 0x10) += 0.036000002f;
            }
            if (*(f32 *)(vars + 0x10) >= 1.0f) {
                *(f32 *)(vars + 0x10) = 1.0f;
                func_00474368(moby, 2, -1);
            }
            wave_spawner_set_height_l05(moby);
        }
        break;
    case 4:
        if (vars[0x18] == 0) {
            func_00474368(moby, 3, -1);
        } else {
            first = *(s32 *)(vars + 0x28) == 1;
            if (timer_tick_pal((s32 *)(vars + 0x28)) != 0) {
                *(f32 *)(vars + 0x10) -= 0.036000002f;
            }
            if (*(f32 *)(vars + 0x10) <= 0.0f) {
                *(f32 *)(vars + 0x10) = 0.0f;
                func_00474368(moby, 1, -1);
            }
            if (first) {
                sound_play_moby_pal(0, 0, moby);
            }
            wave_spawner_set_height_l05(moby);
        }
        break;
    }
    if (moby[0x20] != old && moby[0x20] == 3) {
        sound_play_moby_pal(1, 0, moby);
    }
}
