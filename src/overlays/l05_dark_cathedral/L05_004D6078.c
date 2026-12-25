/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    s32 timer;
    f32 damage;
    f32 speed;
    u8 pad0C[4];
    vu0_q velocity;
    vu0_q target;
} Orb;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xB8 - 0x20];
    struct Moby *owner;
    u8 padBC[4];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    u8 pad00[0xE0];
    vu0_q position;
    u8 padF0[0x2EF0 - 0xF0];
    Moby *moby;
} Player;

typedef struct {
    Player *value;
} PlayerSlot;

typedef struct {
    s32 value;
} IntSetting;

typedef struct {
    f32 value;
} FloatSetting;

extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, void *);
extern f32 angle_add(f32, f32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 collision_ground_height(vu0_q, s32, void *, f32, f32);
extern f32 func_L05_00569978(vu0_q);

FloatSetting D_002221A4 = {0.8f};
FloatSetting D_002221A8 = {0.1f};
IntSetting D_002221AC = {8};
FloatSetting D_002221B0 = {2.0f};
FloatSetting D_002221B4 = {50.0f};
FloatSetting D_002221B8 = {20.0f};
FloatSetting D_002221BC = {4.0f};
FloatSetting D_002221C0 = {10.0f};
FloatSetting D_002221C4 = {2.5f};
extern PlayerSlot D_0021E678;
extern vu0_q D_0023F2A0;

/* Returns the squared horizontal distance between two points. */
static __inline__ f32 dist2_xy(vu0_q a, vu0_q b) {
    vu0_q sum[1];
    vu0_q v = vu0_sub_xyz(a, b);

    sum[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(sum[0]);
}

/* Returns 1 when two points are horizontally more than `range` apart. */
static __inline__ s32 farther(vu0_q a, vu0_q b, f32 range) {
    s32 found = dist2_xy(a, b) > range * range;

    return (u8)found;
}

/* Returns 1 when two points are horizontally less than `range` apart. */
static __inline__ s32 nearer(vu0_q a, vu0_q b, f32 range) {
    s32 found = dist2_xy(a, b) < range * range;

    return (u8)found;
}

/* Returns 1 when the value from func_L05_00569978 at the point is at least 64 above the hero's
   z, probably a ceiling test. */
static __inline__ s32 covered(vu0_q point) {
    s32 found = func_L05_00569978(point) >= vu0_quad_z(D_0021E678.value->position) + 64.0f;

    return (u8)found;
}

/* Sets the z of a vector. */
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Sets x and y to the point at `angle` on a circle of the given radius; z and w are zero. */
static __inline__ void on_circle(vu0_q *out, f32 angle, f32 radius) {
    f32 pair[2];
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    *out = vu0_set_xyz(*out, vu0_join(vu0_quad_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const_q(0, 0)));
}

/* Picks the spot a shell drops on. A shell whose damage is negative takes the hero's own place when its owner is far away
 * and nothing hangs low over the hero; otherwise a few random spots near the hero are tried. Returns 0 if none will do.
 * low is read before it is set, as on the disc: only its z lane is written. */
s32 func_L05_004D6078(Moby *moby, Orb *shell) {
    Vector pos;
    vu0_q low;
    vu0_q best;
    s32 i;

    if (shell->damage < 0.0f) {
        shell->damage = -shell->damage;
        pos.q = D_0021E678.value->position;
        if (farther(moby->owner->position, pos.q, D_002221B0.value)) {
            pos.q = vu0_add_z(pos.q, vu0_const_x(0x3F000000));
            if (covered(pos.q)) {
                set_z(&pos.q, collision_ground_height(pos.q, 0, 0, 0.0f, 32.0f));
                shell->target = pos.q;
                shell->target = vu0_add_z(shell->target, vu0_load_x(D_002221A8.value));
                return 1;
            }
        }
    }
    best = vu0_set_z(low, vu0_const_x(0xBF800000));
    for (i = 0; i < D_002221AC.value; i++) {
        Moby *target = D_0021E678.value->moby;

        if (target) {
            vu0_q dir;
            f32 radius, spread;

            dir = vu0_resize_copy(target->basis[0], -D_002221BC.value);
            radius = rand_range(0.0f, D_002221B8.value);
            spread = D_002221B4.value * 0.017453292f;

            on_circle(&pos.q, angle_add(target->angle[2], rand_range(-spread, spread)), radius);
            pos.q = vu0_add_xyz(dir, pos.q);
            pos.q = vu0_add_xyz(D_0021E678.value->position, pos.q);
        } else {
            on_circle(&pos.q, rand_angle(), D_002221C0.value);
            pos.q = vu0_add_xyz(pos.q, D_0021E678.value->position);
        }
        if (!nearer(moby->owner->position, pos.q, D_002221B0.value)) {
            if (coll_test_line(&D_0021E678.value->position, &pos.q, 2, 0, 0)) {
                vu0_q dir = vu0_sub_xyz(pos.q, D_0021E678.value->position);

                pos.q = vu0_resize_copy(dir, -D_002221A4.value);
                pos.q = vu0_add_xyz(pos.q, D_0023F2A0);
            }
            set_z(&pos.q, collision_ground_height(pos.q, 0, 0, 0.0f, 32.0f));
            if (vu0_quad_z(D_0021E678.value->position) - vu0_read_z(pos.q) > D_002221C4.value && vu0_read_z(best) < vu0_read_z(pos.q)) {
                best = pos.q;
            } else {
                best = vu0_set_z(low, vu0_const_x(0xBF800000));
            }
            shell->target = pos.q;
            shell->target = vu0_add_z(shell->target, vu0_load_x(D_002221A8.value));
            return 1;
        }
    }
    if (vu0_read_z(best) >= 0.0f) {
        shell->target = best;
        shell->target = vu0_add_z(shell->target, vu0_load_x(D_002221A8.value));
        return 1;
    }
    return 0;
}
