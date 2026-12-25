/* Not matching yet: BYTES 20/920 (15 words differ) (tools/try_func.py func_0043CB90 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} Floats;

typedef struct {
    u8 pad0[0x40];
    union {
        vu0_q q;
        Floats f;
    } position;
    u8 pad50[8];
    f32 f58;
    u8 pad5C[0x24];
    vu0_q f80;
    u8 pad90[0x6C];
    s32 fFC;
    s32 f100;
} Hero;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10[4];
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
    vu0_q f50;
    vu0_q f60;
    vu0_q f70;
    vu0_q f80;
    vu0_q f90;
    f32 fA0;
    f32 fA4;
    f32 fA8;
    f32 fAC[5];
    u8 padC0[0x30];
} Track;

typedef struct {
    u8 pad0[0x86];
    s16 f86;
} Mode;

typedef struct {
    u8 pad0[0x50];
    Mode *mode;
    u8 pad54[0xC];
    Track track;
    Hero hero;
    u8 pad260[0x210];
} Camera;

extern Camera D_00229C80[];
f32 D_0021EA54 = 0.0f;
f32 D_0021EA58 = 0.0f;
f32 D_0021EA60 = 0.0f;
extern vu0_q func_0043A558(vu0_q, vu0_q, vu0_q *, f32, f32, f32);
extern f32 func_0043A760(f32 *, f32, f32, f32, f32, f32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

static __inline__ vu0_q length_quad(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q p = vu0_mul(v, v);
    vu0_q ones = vu0_ones();
    vu0_q sum = vu0_sum_acc(p, ones, acc);

    return vu0_sqrt_in_slot(sum, saved);
}

/* Every coordinate moved by the same amount. */
static __inline__ vu0_q nudge(vu0_q v, vu0_q by) {
    __asm__("vaddx.xyz %0, %0, %1x" : "+j"(v) : "j"(by));
    return v;
}

/* Updates a player's camera tracking: a smoothed down direction, the hero's movement split into parts along and across it, a smoothed height and a short history of one hero value. */
void func_0043CB90(s32 player, s32 reset) {
    Camera *camera = &D_00229C80[player];
    Hero *hero = &camera->hero;
    Track *track = &camera->track;
    vu0_q down = vu0_resize_copy(hero->f80, -1.0f);
    vu0_q last;
    s32 i;

    track->f40 = track->f30;
    track->f30 = down;
    if (reset != 0) {
        track->f20 = down;
        track->f50 = 0;
    } else {
        f32 stiffness, damping;

        if (dot(track->f20, down) < -0.98f) {
            down = nudge(down, vu0_const_x(0x3E4CCCCD));
        }
        stiffness = D_0021EA58;
        damping = D_0021EA54;
        if (camera->mode->f86 == 0x20) {
            stiffness = damping = D_0021EA60;
        }
        track->f20 = func_0043A558(track->f20, down, &track->f50, stiffness, damping, 0.0f);
        vu0_normalize(&track->f20);
    }
    last = track->f60;
    track->f70 = vu0_sub_xyz(hero->position.q, last);
    vu0_store_x(&track->fA0, length_quad(track->f70));
    track->fA8 = dot(track->f70, down);
    track->f90 = vu0_resize_at(&down, track->fA8);
    track->f80 = vu0_sub_xyz(track->f70, track->f90);
    track->fA4 = length_of(track->f80);
    track->f80 = scaled(track->f80, 1.0f / track->fA4);
    track->f60 = hero->position.q;
    if (hero->fFC != 0x50 || hero->f100 == 0x11) {
        vu0_q position = hero->position.q;
        f32 x = vec_x(position);
        f32 y = vec_y(position);

        f32 z = func_0043A760(track->f10, track->f8, vec_z(position), 0.0075f, 0.175f, 0.0f);

        track->f0 = x;
        track->f4 = y;
        track->f8 = z;
        track->fC = hero->position.f.z;
    } else {
        track->f0 = vu0_lane_x(hero->position.q);
        track->f4 = vu0_lane_y(hero->position.q);
    }
    for (i = 0; i < 4; i++) {
        track->fAC[i] = track->fAC[i + 1];
    }
    track->fAC[i] = hero->f58;
}
