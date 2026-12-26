/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q direction, push_direction;
    s16 f20;
    s32 burst_seed, f28;
    void *f2C;
    f32 f30;
} Vars;

typedef struct {
    vu0_q bounding_sphere, position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *pvars;
    u8 padB0[0xC];
    s16 class_id;
} Moby;

u8 shot_explosion_frame_phase = 0;
Moby *D_L01_00221B38 = NULL;
extern s32 game_frame_count;
extern s32 multiplayer_match_mode;
extern void random_seed_set(s32);
extern void moby_delete_pal(Moby *);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void sound_play_moby_pal(s32, s32, Moby *);
extern void bubble_spawn(void *, vu0_q, vu0_q, vu0_q, f32, f32, s32, s32);
extern void shot_explosion_throw_pieces(Moby *, vu0_q, vu0_q);
extern void tracked_mobys_tick_and_queue_draw(Moby *);

/* The up axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return up[0];
}

/* A burst of pieces that fly off along a direction, after which the ground is marked and older bursts are cleared. */
void shot_explosion_update(Moby *moby) {
    Vars *vars = moby->pvars;

    shot_explosion_frame_phase = game_frame_count % 4;
    switch (moby->state) {
    case 0:
        vars->f20 = 0x1D;
        sound_play_moby_pal(0, 0, moby);
        func_00474368(moby, 1, -1);
        break;
    case 1: {
        s32 count, i;
        vu0_q dir;

        if (multiplayer_match_mode == 1) {
            random_seed_set(vars->burst_seed);
        }
        count = multiplayer_match_mode == 1 ? 6 : 10;
        for (i = 0; i < count; i++) {
            vu0_q offset, spread, aim;
            f32 speed, push;

            vector_random_speed_pal(&offset, 0.0f, 0.25f);
            offset = vu0_add_xyz(offset, moby->position);
            vector_random_speed_pal(&spread, 0.0f, 0.9f);
            speed = rand_range_pal(4.2f, 7.7999997f) * 0.020000001f;
            aim = spread;
            aim = vu0_add_xyz(aim, vars->direction);
            spread = vu0_resize_copy(aim, speed);
            push = rand_range_pal(0.05f, 0.2f);
            spread = vu0_add_xyz(spread, vu0_scale_xyz(vars->push_direction, vu0_float_x(push)));
            bubble_spawn(vars->f2C, offset, spread, up_axis(), rand_range_pal(1.5f, 3.0f), vars->f30, vars->f28, 500);
        }
        dir = vars->push_direction;
        vu0_normalize(&dir);
        shot_explosion_throw_pieces(moby, dir, vars->direction);
        func_00474368(moby, 3, -1);
        if (D_L01_00221B38 != NULL && D_L01_00221B38->state != 0xFE && D_L01_00221B38->state != 0xFD && D_L01_00221B38->class_id == 0x20B6) {
            break;
        }
        D_L01_00221B38 = moby;
        func_00474368(moby, 2, -1);
        /* fall through */
    }
    case 2:
        tracked_mobys_tick_and_queue_draw(moby);
        break;
    case 3:
        moby_delete_pal(moby);
        break;
    }
}
