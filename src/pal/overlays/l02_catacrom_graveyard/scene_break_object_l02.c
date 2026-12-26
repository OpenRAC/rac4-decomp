/* cflags: -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
} Moby;

typedef struct {
    s32 a, b, c, d;
} Params;

typedef struct {
    vu0_q pos;
    u8 p10[0x470 - 0x10];
} CameraView;

typedef struct {
    u8 p0[2];
    u8 sprite;
    u8 blend_mode;
    u8 p4[5];
    u8 f9;
} Particle;

extern s32 current_view;
f32 scene_break_debris_speed = 10.0f;
f32 D_0021E338 = 10.0f;
f32 D_0021E33C = 4.0f;
extern Params scene_break_debris_colors;
extern s32 D_00223220;
extern CameraView view_cameras[];
extern u8 *particle_texture_lists[];
extern void *debris_particle_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, Params *, s32, s16, s16, f32, f32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);

/* Joins two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* True except once in n times. */
static __inline__ s32 mostly(s32 n) {
    return rand_below_pal(n) != 0;
}

/* Breaks an object: throws three chunks of debris from a point towards the camera and gives off thirty sparks. */
void scene_break_object_l02(Moby *moby, vu0_q pos) {
    s32 i, n;
    vu0_q velocity, *step, *place;
    u32 pale;

    for (i = 0; i < 3; i++) {
        f32 heading, speed, pitch;
        s32 color, life;

        {
            vu0_q velocity;
            Params params;

            heading = math_atan2_pal(vec_x(view_cameras[current_view].pos) - vec_x(moby->pos), vec_y(view_cameras[current_view].pos) - vec_y(moby->pos));
            speed = rand_range_pal(scene_break_debris_speed * 0.3f, scene_break_debris_speed) * 0.020000001f;
            pitch = rand_range_signed_pal(0.0f, 1.3962634f);
            velocity = vector_from_angles_pal(&D_00223220, speed, angle_add_pal(heading, rand_range_signed_pal(0.0f, 1.5707964f)), pitch);
            color = 0x7F3F81A3;
            if (rand_below_pal(3)) {
                color = 0x7F519DC5;
            }
            params = scene_break_debris_colors;
            life = (rand_int_pal(100, 250) * 5 + 2) / 6;
            debris_particle_spawn(&pos, &velocity, life, 1, 0, color, &params, 0, rand_int_pal(250, 300), 400, D_0021E33C,
                          D_0021E338);
        }
    }
    step = &velocity;
    velocity = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0));
    place = &moby->pos;
    pale = 0x302A5C68;
    for (n = 0; n < 30; n++) {
        f32 x = rand_range_signed_pal(0.0f, 0.05f);
        f32 y = rand_range_signed_pal(0.0f, 0.05f);
        s32 mode;
        u32 color;
        Particle *part;

        velocity = vu0_set_xy(velocity, vu0_from_quad(join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0))));
        mode = rand_int_pal(-1, 1);
        color = 0x133E49;
        if (mostly(2)) {
            color = pale;
        }
        part = particle_spawn_size_color_blend(place, step, 25, mode, color, 0x133E49, 189000.0f, 66150.0f, rand_range_pal(0.6f, 1.0f), 0);
        if (part) {
            part->f9 = 0xF2;
            part->blend_mode = 0x44;
            part->sprite = mostly(6) ? particle_texture_lists[4][0] : particle_texture_lists[97][3];
        }
    }
}
