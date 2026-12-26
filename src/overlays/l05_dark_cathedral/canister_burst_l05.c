/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef struct {
    u8 pad0[0x2C];
    s32 heavy_bomblets;
    s32 path;
} CanisterVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    CanisterVars *vars;
    u8 padB0[8];
    struct Moby *parent;
} Moby;

s32 canister_burst_bomblet_count_l05 = 0x11;
extern s32 D_0022014C;
extern s32 zero_vector[2];
extern s32 D_002237D0;

extern s32 sound_play_moby(s32, s32, void *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern Moby *bomblet_spawn_l05(vu0_q *, vu0_q *, s32, s32, s32);
extern void projectile_path_release(s32);

/* Stores v scaled to length 1. */
static __inline__ void unit_vector(vu0_q *out, vu0_q v) {
    vu0_normalize(&v);
    *out = v;
}

/* Sets the second row to the cross product of the other two. */
static __inline__ void cross(vu0_q *m) {
    m[1] = vu0_cross_xyz(m[0], m[2], m[0]);
}

/* Turns v by the rows of m. */
static __inline__ void turn(vu0_q *v, const vu0_q *m) {
    *v = vu0_turn(*v, m);
}

/* A random speed per second between two limits, as a step per frame. */
static __inline__ f32 per_frame(f32 low, f32 high) {
    return rand_range(low, high) * (1.0f / 60.0f);
}

/* A random number between two limits. */
static __inline__ f32 between(f32 low, f32 high) {
    return rand_range(low, high);
}

/* Bursts a canister: two explosions, then a spray of small bombs in random directions around the up vector. */
void canister_burst_l05(Moby *moby) {
    Vector basis[3];
    vu0_q direction;
    CanisterVars *vars = moby->vars;
    Moby *bomb;
    f32 strength;
    f32 heading;
    f32 elevation;
    f32 speed;
    s32 i;
    s32 j;

    sound_play_moby(0, 0, moby);
    strength = 0.7f;
    for (j = 0; j < 2; j++) {
        explosion_spawn(moby->position, 1, 14, 10, 15, 10, 20, 0, strength, 0.0f, 0.0f, 0.0f, 1, 0, 1, 0, 0, 0, 0,
                      D_0022014C, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF,
                      0x3064FF, 0, 0, 0, *(vu0_q *)zero_vector);
        strength += 0.3f;
    }
    up_vector_at(&moby->position, &basis[2].q, 0);
    unit_vector(&basis[0].q, vu0_join(vu0_load_xy(basis[2].f[2], basis[2].f[2]), vu0_z_float_q(-(basis[2].f[0] + basis[2].f[1]))));
    cross(&basis[0].q);
    basis[0].f[3] = 0.0f;
    basis[1].f[3] = 0.0f;
    basis[2].f[3] = 0.0f;
    for (i = 0; i < canister_burst_bomblet_count_l05; i++) {
        heading = rand_angle();
        if (vars->heavy_bomblets != 0) {
            elevation = between(0.69813168f, 1.30899692f);
            speed = per_frame(4.0f, 12.0f);
        } else {
            elevation = between(0.87266463f, 1.57079637f);
            speed = per_frame(4.0f, 9.0f);
        }
        direction = vu0_from_quad(vector_from_angles(&D_002237D0, speed, heading, elevation));
        direction = vu0_set_w(direction, vu0_w_bits(0));
        turn(&direction, &basis[0].q);
        bomb = bomblet_spawn_l05(&moby->position, &direction, i, vars->heavy_bomblets, 0);
        if (bomb != NULL) {
            bomb->parent = moby->parent;
        }
    }
    projectile_path_release(vars->path);
}
