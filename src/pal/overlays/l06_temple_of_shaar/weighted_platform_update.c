#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void proximity_link_start(u8 *);
extern f32 proximity_link_target_level(u8 *);
extern s32 sound_is_playing_on_moby_pal(u8 *, s32);
extern s16 sound_play_moby_pal(s32, s32, u8 *);
extern void sound_stop_handle(s32);
extern f32 math_approach_accel(f32 *, f32 *, f32, f32, f32, f32);
extern void weighted_platform_lower_l06(u8 *, f32);
extern void proximity_link_queue_draw(u8 *);
extern void func_00474368(u8 *, s32, s32);

// Per-frame update of an object whose level at vars+4 follows a target at vars+8 (smoothed by
// math_approach_accel with 0.0144, 0.0144, 0.06): state 1 takes the target from `proximity_link_target_level` and
// keeps one `sound_play_moby_pal`(0, 4) handle at vars+0x18 alive while the level moves (dropped with
// `sound_stop_handle` when it reaches it); state 2 goes to 3 once the level is at or below the target,
// state 4 goes to 5 once it is at or above it; state 3 only calls `proximity_link_queue_draw`.
void weighted_platform_update(u8 *moby) {
    u8 *vars;
    f32 t;

    if (*(u8 **)(moby + 0xAC) == NULL) {
        return;
    }
    if (moby[0x20] == 0) {
        proximity_link_start(moby);
    }
    vars = *(u8 **)(moby + 0xAC);
    switch (moby[0x20]) {
    case 1:
        t = proximity_link_target_level(moby);
        *(f32 *)(vars + 8) = t;
        if (*(f32 *)(vars + 4) != t) {
            if (*(s16 *)(vars + 0x18) != -1 && sound_is_playing_on_moby_pal(moby, *(s16 *)(vars + 0x18)) == 0) {
                *(s16 *)(vars + 0x18) = -1;
            }
            if (*(s16 *)(vars + 0x18) == -1) {
                *(s16 *)(vars + 0x18) = sound_play_moby_pal(0, 4, moby);
            }
        } else if (*(s16 *)(vars + 0x18) != -1) {
            sound_stop_handle(*(s16 *)(vars + 0x18));
            *(s16 *)(vars + 0x18) = -1;
        }
        math_approach_accel((f32 *)(vars + 4), (f32 *)(vars + 0xC), *(f32 *)(vars + 8), 0.014400001f, 0.014400001f, 0.060000002f);
        weighted_platform_lower_l06(moby, *(f32 *)(vars + 4));
        proximity_link_queue_draw(moby);
        break;
    case 2:
        math_approach_accel((f32 *)(vars + 4), (f32 *)(vars + 0xC), *(f32 *)(vars + 8), 0.014400001f, 0.014400001f, 0.060000002f);
        weighted_platform_lower_l06(moby, *(f32 *)(vars + 4));
        proximity_link_queue_draw(moby);
        if (*(f32 *)(vars + 4) <= *(f32 *)(vars + 8)) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        proximity_link_queue_draw(moby);
        break;
    case 4:
        math_approach_accel((f32 *)(vars + 4), (f32 *)(vars + 0xC), *(f32 *)(vars + 8), 0.014400001f, 0.014400001f, 0.060000002f);
        weighted_platform_lower_l06(moby, *(f32 *)(vars + 4));
        proximity_link_queue_draw(moby);
        if (*(f32 *)(vars + 4) >= *(f32 *)(vars + 8)) {
            func_00474368(moby, 5, -1);
        }
        break;
    case 5:
        break;
    }
}
