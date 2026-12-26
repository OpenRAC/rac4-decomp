/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[8];
    s32 target;
    u8 padC[3];
    u8 fF;
    u8 pad10[4];
    s32 sound_handle;
} Vars;
typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern s32 D_00223220[2];
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern vu0_q moby_cover_sphere_get_pal(s32);
extern f32 rand_angle_pal(void);
extern s32 rand_int_pal(s32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern f32 rand_range_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ s32 frames_50(s32 n) {
    return (n * 5 + 2) / 6;
}

/* The distance between two points; ones is (1, 1, 1, 1). */
static __inline__ f32 distance(vu0_q a, vu0_q b, vu0_q ones) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    a = vu0_mul(a, a);
    return vu0_read_x(vu0_sqrt_in_slot(vu0_sum_slot_xyz(a, ones, saved), saved));
}

/* Sets the w lane of a vector in place. */
static __inline__ void set_w(vu0_q *v, vu0_q w) {
    *v = vu0_set_w(*v, w);
}

/* Draws four sparks into the point of a charging weapon, from places round its target, and starts its sound. */
void aimed_mount_charge_sparks_draw(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q spot;
    vu0_q speed;
    vu0_q drag;
    vu0_q target;
    vu0_q ones;
    s32 i;

    if (vars->sound_handle == -1) {
        vars->sound_handle = sound_play_moby_pal(0, 4, moby);
    }
    vars->fF = 1;
    moby_joint_world_position_pal(moby, 0, &spot);
    target = moby_cover_sphere_get_pal(vars->target);
    ones = vu0_ones();
    for (i = 0; i < 4; i++) {
        f32 radius = vec_w(target) - 0.1f;
        f32 turn = rand_angle_pal();
        vu0_q start = vu0_add_xyz(target, vector_from_angles_pal(D_00223220, radius, turn, rand_angle_pal()));
        s32 delay = frames_50(rand_int_pal(1, 1));
        s32 life = frames_50(rand_int_pal(0x28, 0x50));
        s32 fade = frames_50(rand_int_pal(4, 8));
        f32 length = distance(start, spot, ones);
        f32 inverse = 1.0f / length;
        f32 rate = length / (f32)(delay + (life >> 1) + 1);
        vu0_q way = vu0_sub_xyz(start, spot);
        s32 color;
        vu0_q slow;

        slow = 0;
        way = vu0_scale_xyz(way, vu0_float_x(rate));
        way = vu0_scale_xyz(way, vu0_float_x(inverse));
        speed = way;
        set_w(&speed, vu0_w_bits(0x3DCCCCCD));
        drag = 0;
        slow = vu0_set_w(slow, vu0_w_bits(0x3F547AE1));
        drag = slow;
        color = color_mix_pal(0x10FF6020, 0x20FF6020, rand_range_pal(0.0f, 1.0f));
        particle_spawn_type2(&spot, &speed, &drag, color, color, delay, life, fade, 0x1003E);
    }
}
