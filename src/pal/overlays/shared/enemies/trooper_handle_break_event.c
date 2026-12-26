/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0x34 - 0x20];
    u16 flags;
    u8 p36[0xF8 - 0x36];
    f32 yaw;
} Moby;

typedef struct {
    s32 a, b, c, d;
} Params;

typedef struct {
    vu0_q pos;
    u8 p10[0x470 - 0x10];
} View;

typedef struct {
    u8 p0[2];
    u8 sprite;
    u8 blend_mode;
    u8 p4[5];
    u8 f9;
} Particle;

extern s32 current_view;
f32 trooper_debris_max_speed = 10.0f;
f32 trooper_debris_end_scale = 10.0f;
f32 trooper_debris_start_scale = 4.0f;
extern Params trooper_debris_colors;
extern f32 D_00222C8C[2];
extern s32 D_00223220;
extern View cameras[];
extern u8 *particle_texture_table[];
extern void *debris_particle_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, Params *, s32, s16, s16, f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern f32 moby_compute_anim_time(Moby *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void moby_walk_to_pal(Moby *, vu0_q, f32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);

/* Joins two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Handles an event of a breakable object: 0 breaks it into three chunks, 1 gives off sparks near the camera and pushes it
 * ahead, 4 hides it. ahead is read before it is set, as on the disc: only its w is left. */
s32 trooper_handle_break_event(Moby *moby, s32 event) {
    s32 i;

    switch (event) {
    case 0:
        sound_play_moby_pal(13, 0, moby);
        for (i = 0; i < 3; i++) {
            f32 heading, speed, pitch;
            s32 color, small, life;

            {
                vu0_q pos = moby->pos;
                vu0_q velocity;
                Params params;

                heading = math_atan2_pal(vec_x(cameras[current_view].pos) - vec_x(pos), vec_y(cameras[current_view].pos) - vec_y(pos));
                speed = rand_range_pal(trooper_debris_max_speed * 0.3f, trooper_debris_max_speed) * 0.020000001f;
                pitch = rand_range_signed_pal(0.0f, 1.3962634f);
                velocity = vector_from_angles_pal(&D_00223220, speed, angle_add_pal(heading, rand_range_signed_pal(0.0f, 1.5707964f)), pitch);
                color = 0x7F3F81A3;
                if (rand_below_pal(3)) {
                    color = 0x7F519DC5;
                }
                params = trooper_debris_colors;
                if (D_00222C8C[0] < 0.8f && rand_below_pal(4) == 0) {
                    small = 1;
                } else {
                    small = 0;
                }
                life = (rand_int_pal(100, 250) * 5 + 2) / 6;
                debris_particle_spawn(&pos, &velocity, life, small, 0, color, &params, 0, rand_int_pal(250, 300), 400, trooper_debris_start_scale,
                              trooper_debris_end_scale);
            }
        }
        break;
    case 1:
        if (moby_compute_anim_time(moby) < 34.0f) {
            vu0_q velocity, *step, *place;
            u32 pale;

            step = &velocity;
            velocity = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0));
            place = &moby->pos;
            pale = 0x302A5C68;
            for (i = 0; i < 30; i++) {
                f32 x = rand_range_signed_pal(0.0f, 0.05f);
                f32 y = rand_range_signed_pal(0.0f, 0.05f);
                s32 mode;
                u32 color;
                Particle *part;

                velocity = vu0_set_xy(velocity, join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)));
                mode = rand_int_pal(-1, 1);
                color = 0x133E49;
                if (rand_below_pal(2)) {
                    color = pale;
                }
                part = particle_spawn_size_color_blend(place, step, 25, mode, color, 0x133E49, 189000.0f, 66150.0f,
                                     rand_range_pal(0.6f, 1.0f), 0);
                if (part) {
                    part->f9 = 0xF2;
                    part->blend_mode = 0x44;
                    part->sprite = rand_below_pal(6) ? particle_texture_table[4][0] : particle_texture_table[97][3];
                }
            }
        }
        {
            vu0_q ahead, lanes;
            f32 pair[2];
            s32 vf15;

            lanes = vu0_call_c60(moby->yaw, vf15);
            pair[0] = vec_x(lanes);
            pair[1] = vec_x(__builtin_prot3w(lanes));
            ahead = vu0_set_xyz(ahead, join(vu0_quad_floats(pair[1], pair[0]), vu0_pair_const_q(0, 0)));
            ahead = vu0_add_xyz(ahead, moby->pos);
            moby_walk_to_pal(moby, ahead, 0.017352002f);
        }
        break;
    case 4:
        moby->flags |= 0x1000;
        func_00474368(moby, 1, -1);
        break;
    }
    return 1;
}
