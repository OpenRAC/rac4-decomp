/* cflags: -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_08.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x390];
    vu0_q forward;
} HeroBody;

typedef struct {
    u8 pad0[0x2EFC];
    HeroBody *body;
} Hero;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 drawn;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x54 - 0x36];
    u8 sequence;
    u8 sequenceFlags;
    u8 pad56[0xBE - 0x56];
    u8 entered;
    u8 padBF[0xC0 - 0xBF];
    vu0_q matrix[3];
} Moby;

f32 spectator_wave_start_level = 2.0f;
f32 spectator_return_idle_level = 3.0f;
f32 spectator_cheer_start_level = 4.0f;
s32 spectator_wave_period_frames = 0x258;
f32 spectator_wave_angle_window = 0.06981317f;
extern s32 *hero_count_ptr;
extern s32 game_frame_count[];
extern Hero *local_hero_get_pal(s32);
extern s32 rand_below_pal(s32);
extern void moby_set_anim(Moby *, s32, f32, s32);
extern void func_00474368(Moby *, s32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_distance(f32, f32);
extern f32 angle_add_pal(f32, f32);

static __inline__ s32 enterState(Moby *moby) {
    if ((moby->entered ^ 1) & 1) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Hides the spectator unless a player faces it, then plays its idle, cheer and wave animations. */
void spectator_update(Moby *moby) {
    vu0_q dot[1];
    vu0_q centre;
    f32 wave_angle, heading;
    s32 watched = 0;
    s32 i;
    f32 threshold = 2.5f;

    for (i = 0; i < *hero_count_ptr; i++) {
        HeroBody *body = local_hero_get_pal(i)->body;
        vu0_q *rows = moby->matrix;
        dot[0] = vu0_reduce_scheduled_xyz(vu0_mul(body->forward, rows[1]), vu0_ones());
        if (vec_x(dot[0]) <= 0.0f) {
            watched = 1;
        }
    }
    if (!watched) {
        moby->drawn = 0;
        moby->flags |= 1;
        return;
    }
    moby->drawn = 1;
    moby->flags &= ~1;

    switch (moby->state) {
    case 1:
        if (enterState(moby)) {
            if (moby->sequence != rand_below_pal(2)) {
                moby_set_anim(moby, rand_below_pal(2), 0.0f, 8);
            }
        }
        if (spectator_cheer_start_level < threshold && rand_below_pal(60) == 0) {
            func_00474368(moby, 2, -1);
        } else if (threshold < spectator_wave_start_level && rand_below_pal(60) == 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 2:
        if (enterState(moby)) {
            if (moby->sequence != rand_below_pal(2) + 2) {
                moby_set_anim(moby, rand_below_pal(2) + 2, 0.0f, 8);
            }
        } else if (threshold < spectator_return_idle_level && rand_below_pal(60) == 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        wave_angle = (f32)(game_frame_count[0] % spectator_wave_period_frames) * -6.2831855f / (f32)spectator_wave_period_frames + 3.1415927f;
        centre = vu0_pack(vu0_pair_const(0x43FA0000, 0x44160000), vu0_pair_const(0x43FA0000, 0x3F800000));
        heading = math_atan2_pal(vec_x(moby->position) - vec_x(centre), vec_y(moby->position) - vec_y(centre));
        if (angle_distance(heading, wave_angle) < spectator_wave_angle_window
            || angle_distance(heading, angle_add_pal(wave_angle, 3.1415927f)) < spectator_wave_angle_window) {
            if (moby->sequence != 4) {
                moby_set_anim(moby, 4, 0.0f, 8);
            }
        } else if (moby->sequenceFlags & 2) {
            if (moby->sequence != rand_below_pal(2)) {
                moby_set_anim(moby, rand_below_pal(2), 0.0f, 8);
            }
        }
        if (spectator_return_idle_level < threshold && rand_below_pal(60) == 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
}
