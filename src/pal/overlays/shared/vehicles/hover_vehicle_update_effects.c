/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x47];
    u8 state;
    u8 pad68[0x44];
    u8 *vars;
    u8 padB0[0x40];
    f32 pitch;
    f32 roll;
} Moby;

extern s32 current_level;
extern s32 is_multiplayer[1];
extern s32 local_play_mode;
extern u8 D_L00_00222390[4];
extern u8 D_L04_003A4640[];
extern s32 timer_tick_pal(void *);
extern s32 timer_tick_byte(void *);
extern s32 message_request_once_per_level_pal(s16, s16, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void vehicle_emit_wreck_effects(void *, Moby *, s32, void *);
extern void hover_vehicle_animate_thrusters(Moby *);
extern void hover_vehicle_spawn_splashes(Moby *, void *, s32, s32, s32);
extern void hover_vehicle_bend_leg_joint(void *, s32);
extern void hover_vehicle_bend_hind_leg_joint(void *, s32);
extern void hover_vehicle_spawn_wheel_spray(Moby *);
extern void walker_throw_foot_dust(Moby *);
extern void hover_vehicle_update_flaps(Moby *);
extern void hover_vehicle_spawn_exhaust_smoke(Moby *);

/* Lets the object sink and tilt while its timer runs, with a sound and a shake at the start, then moves its parts. */
void hover_vehicle_update_effects(Moby *moby) {
    u8 *vars = moby->vars;
    u8 *data = *(u8 **)(vars + 0x2D0);
    s32 time;

    if (moby->state == 0xB || (moby->state == 9 && (*(u16 *)(vars + 0x314) & 8))) {
        if (moby->state == 0xB) {
            time = *(s32 *)(data + 0x2C8);
            timer_tick_pal(data + 0x2C8);
        } else {
            time = *(vars + 0x2D6);
            timer_tick_byte(vars + 0x2D6);
        }
        if (time >= 0x94) {
            if (time == 0x96) {
                sound_play_moby_pal(0xD, 0, moby);
                if (is_multiplayer[0] == 0 && local_play_mode == 0 && current_level == 4) {
                    message_request_once_per_level_pal(0x26C1, 0x6A, 2);
                }
            }
            rand_range_pal(-1.5f, 1.5f);
            rand_range_pal(-1.5f, 1.5f);
            rand_range_pal(-1.0f, 0.0f);
            hover_vehicle_spawn_splashes(moby, D_L00_00222390, 2, 0x14, 1);
        }
        moby->pitch += 0.0034906587f;
        moby->roll += 0.0034906587f;
        moby->position = vu0_sub_z(moby->position, vu0_const_x(0x3C449BA7));
        *(s32 *)(data + 0x2F0) = 0;
        qzero(data + 0x250);
    }
    hover_vehicle_update_flaps(moby);
    hover_vehicle_animate_thrusters(moby);
    hover_vehicle_spawn_wheel_spray(moby);
    walker_throw_foot_dust(moby);
    hover_vehicle_spawn_exhaust_smoke(moby);
    hover_vehicle_bend_leg_joint(vars, 0);
    hover_vehicle_bend_leg_joint(vars, 1);
    hover_vehicle_bend_hind_leg_joint(vars, 2);
    hover_vehicle_bend_hind_leg_joint(vars, 3);
    vehicle_emit_wreck_effects(data, moby, 5, D_L04_003A4640);
}
