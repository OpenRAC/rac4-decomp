/* cflags: @divpad -mvu0-use-vf0-vf9 -fno-rerun-loop-opt */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"

/* The quaternion that turns by an angle about an axis of any length. */
static __inline__ void quaternion_about(vu0_q *out, vu0_q axis, f32 angle) {
    vu0_normalize(&axis);
    *out = vu0_axis_quat(axis, angle * 0.5f);
}

/* A quaternion times the root of 2, as vu0_spin_back wants it. */
static __inline__ void scale_to(vu0_q *out, const vu0_q *q) {
    *out = vu0_scale_root2(*q);
}

/* v turned about an axis of any length. */
static __inline__ void turn_about(vu0_q *out, vu0_q v, vu0_q axis, f32 angle) {
    vu0_q q, scaled;

    quaternion_about(&q, axis, angle);
    scale_to(&scaled, &q);
    *out = vu0_spin_back(v, scaled);
}

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x20 - 0x11];
    vu0_q f20;
    u8 pad30[0x40 - 0x30];
    void *f40;
} Type2;

typedef struct {
    s32 f0;
    f32 f4;
    s32 f8;
} Type1;

typedef struct {
    u8 pad0[8];
    Type1 *f8;
} Type0;

extern Type2 *sound_from_handle(s16);
extern f32 func_L00_005F0328(vu0_q);
extern s32 func_L00_0066D510(s32, s32, void *, s32);
extern s32 func_L00_0066D6B0(s16, s32);
extern vu0_q camera_position[];
f32 D_00222008 = 0.0f;
extern f32 D_0021DE04;

/* The height of the sky over a place. */
static __inline__ void read_height(f32 *height, const vu0_q *place) {
    *height = func_L00_005F0328(*place);
}

/* Whether a is less than b. */
static __inline__ s32 is_below(f32 a, f32 b) {
    return a < b;
}

/* Finds the slot of a sound handle. */
static __inline__ void find_slot(Type2 **slot, s32 handle) {
    *slot = sound_from_handle(handle);
}

/* Reads the ambience's level. */
static __inline__ void read_level(f32 *level) {
    *level = D_00222008;
}

/* Whether a slot is busy. */
static __inline__ void read_state(s32 *playing, const Type2 *slot) {
    *playing = slot->f10 != 0;
}

/* Whether a sound still plays for its owner. */
static __inline__ s32 is_playing(s32 handle, Type0 *self) {
    s32 playing = 0;
    Type2 *slot;

    find_slot(&slot, handle);
    if (slot != NULL && self == slot->f40) {
        read_state(&playing, slot);
    }
    return playing;
}

/* Moves a sound to a place. */
static __inline__ void set_place(s32 handle, const vu0_q *place) {
    Type2 *slot;

    find_slot(&slot, handle);
    if (slot != NULL) {
        slot->f20 = *place;
    }
}

/* FAKEMATCH: the disc saves $s2, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L00_00592008(Type0 *self) __attribute__((register_precision(s2, 128)));

/* Loops an ambience whose volume follows how much of a circle round the camera lies under the sky. How the small steps are
 * split into helpers is a guess that gives the disc's code. */
void func_L00_00592008(Type0 *self) {
    vu0_q sample, offset, axis;
    Type1 *vars = self->f8;
    f32 coverage, angle, height;

    coverage = 0.0f;
    offset = vu0_pack(vu0_pair_const(0x40800000, 0), vu0_pair_const(0, 0x3F800000));
    axis = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x3F800000, 0));
    angle = 0.0f;
    do {
        turn_about(&sample, offset, axis, angle);
        sample = vu0_add_xyz(camera_position[0], sample);
        read_height(&height, &sample);
        if ((u8)is_below(height, vu0_lane_z(camera_position[0]))) {
            coverage += 0.05f;
        }
        angle += 0.31415927f;
    } while (angle < 6.2831855f);
    if (D_00222008 < coverage) {
        D_00222008 += D_0021DE04 * 0.2f;
    } else {
        D_00222008 -= D_0021DE04 * 0.75f;
    }
    if (D_00222008 > 1.0f) {
        D_00222008 = 1.0f;
    } else if (D_00222008 < 0.0f) {
        D_00222008 = 0.0f;
    }
    if (is_playing(vars->f8, self)) {
        f32 level;

        read_level(&level);
        func_L00_0066D6B0(vars->f8, (s32)((vars->f4 + level) / (vars->f4 + 1.0f) * 1024.0f));
    }
    set_place(vars->f8, camera_position);
    if (!is_playing(vars->f8, self)) {
        vars->f8 = func_L00_0066D510(vars->f0, 0x15, self, 0x400);
    }
}
