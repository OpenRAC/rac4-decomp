/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    s32 f10;
} Kind;

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    s32 f20;
    Kind *f24;
    u8 pad28[0x70];
    s32 f98;
    u8 pad9C[0x20];
    s16 fBC;
} Moby;

typedef struct {
    u8 pad00[0x50];
    vu0_q f50;
} LookPoint;

typedef struct {
    vu0_q f0;
    u8 pad10[0x1C];
    f32 f2C;
} Arm;

typedef struct {
    u8 pad00[0x30];
    f32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    s16 f3A;
    u8 pad3C[0x10];
    s16 f4C;
    s16 f4E;
} Sweep;

typedef struct {
    u8 pad00[0x30];
    vu0_q f30;
    u8 pad40[0x30];
    u8 *f70;
    u8 pad74[0x20];
    s32 f94;
} Camera;

typedef struct {
    u8 pad00[0x100];
    f32 f100;
    f32 f104;
} Pad;

typedef struct {
    u8 pad00[0x80];
    vu0_q f80;
    u8 pad90[0x60];
    void *fF0;
    u8 padF4[0xC];
    s32 f100;
    u8 pad104[0x18];
    s32 f11C;
    u8 pad120[0xB];
    u8 f12B;
    u8 pad12C[0x8];
    Pad *f134;
} Hero;

typedef struct {
    u8 pad00[0x20];
    vu0_q f20;
    vu0_q f30;
} View;

typedef struct {
    vu0_q f0;
    u8 pad10[0x44];
    u8 *f54;
    u8 pad58[0x40C];
    s32 f464;
    u8 pad468[0x8];
} Player;

extern Player D_00230380[];
extern s32 D_L00_002221D8[2];
extern f32 D_L00_00222088;
extern Moby *D_L01_00247900[];
extern Moby *D_L00_003E4B90[];
extern vu0_q coll_hit_point;

s32 coll_test_sphere(vu0_q *, s32, void *, s32, f32);
void func_L00_0058EC78(s32, f32, f32, f32);
s32 func_L00_005EAAE0(Moby *);
f32 func_00454170(f32);
s32 camera_arm_sweep_collision(Camera *);
s32 func_L00_0058D4D0(Camera *);
s32 camera_arm_resolve_walls(Camera *);
s32 timer_tick_short(s16 *);
f32 math_lerp_cosine(f32, f32, f32);
s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
s32 point_is_inside_shape(vu0_q *);
void camera_reset(s32, s32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The length of a vector. */
static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    vu0_q sum = vu0_mul(v, v);
    s32 acc;

    sum = vu0_sum_acc(sum, vu0_ones(), acc);
    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* Stores a vector. */
static __inline__ void set_to(vu0_q *out, vu0_q v) {
    *out = v;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;

    set_to(&r, v);
    vu0_normalize(&r);
    return r;
}

/* The quaternion of a turn about a unit axis; x has the sine and the cosine of half the angle. */
static __inline__ void quat_to(vu0_q *quat, const vu0_q *unit, const vu0_q *x) {
    *quat = vu0_sub_y_w(vu0_scale_xyz(*unit, *x), vu0_clear(), *x);
}

/* The quaternion of a turn about an axis. */
static __inline__ void axis_quat(vu0_q *quat, vu0_q axis, f32 angle) {
    vu0_q unit = unit_of(axis);
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    quat_to(quat, &unit, &lanes);
}

/* A vector turned around an axis. */
static __inline__ void turn_about(vu0_q *out, vu0_q in, vu0_q axis, f32 angle) {
    vu0_q quat;

    axis_quat(&quat, axis, angle);
    *out = vu0_spin_back(in, vu0_scale_root2(quat));
}

/* FAKEMATCH: the disc saves $s7 and $fp, which hold the word of the root of 2, with sq. The words are 32-bit variables (their place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L00_0058DF50(Camera *camera) __attribute__((register_precision(s7, 128)));

/* Keeps the follow camera out of obstacles: turns off the collision of most objects near the arm
   (and restores it at the end), swings the arm away from the classes that stay solid, runs the
   sweeps along the arm and eases the pull-in back out. Resets the camera when the view along the
   arm stays blocked for 25 frames or the camera is left too far behind. */
void func_L00_0058DF50(Camera *camera) {
    vu0_q middle, side, across, target, back;
    u8 *follow = camera->f70;
    Player *player = &D_00230380[camera->f94];
    Hero *hero = (Hero *)((u8 *)player + 0x150);
    Arm *arm = (Arm *)(follow + 0x180);
    LookPoint *point = (LookPoint *)(follow + 0x60);
    Sweep *sweep = (Sweep *)(follow + 0x210);
    View *view = (View *)((u8 *)player + 0x60);
    s32 pushed = 0;
    s32 count;
    s32 hidden = 0;
    s32 i, j, added;
    s32 *flags;
    f32 distance;

    middle = vu0_lerp_xyz(point->f50, player->f0, vu0_const_x(0x3F000000));
    count = coll_test_sphere(&middle, 1, hero->fF0, 0, (arm->f2C - sweep->f30 + 1.5f) * 0.5f);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            Moby *moby = D_L01_00247900[i];

            if (moby->fBC == 0x191F || moby->fBC == 0x1920) {
                func_L00_0058EC78(camera->f94, -1.0f, -1.0f, D_L00_00222088);
            }
            if (moby->f98 != 0 && (!func_L00_005EAAE0(moby) || moby->fBC == 0xB6B)) {
                if (moby->fBC != 0x477 && moby->fBC != 0xB && moby->fBC != 0x1AD6 && moby->fBC != 0x1ADA
                    && moby->fBC != 0x1944 && moby->fBC != 0x18DE && moby->fBC != 0x1F89 && moby->fBC != 0x1CAA
                    && moby->fBC != 0x109E && moby->fBC != 0x109F && moby->fBC != 0x253A) {
                    D_L00_003E4B90[hidden++] = moby;
                    moby->f98 = 0;
                } else {
                    vu0_q offset = vu0_sub_xyz(moby->f10, point->f50);
                    f32 slope = dot(view->f30, offset);

                    side = vu0_sub_xyz(offset, vu0_scale_xyz(view->f30, vu0_float_x(slope)));
                    side = unit_of(side);
                    slope = dot(side, arm->f0) / (arm->f2C - sweep->f30);
                    if (fabs_asm(1.5707964f - func_00454170(slope)) < 0.43633232f) {
                        across = vu0_cross_xyz(arm->f0, view->f30, arm->f0);
                        across = unit_of(across);
                        slope = dot(across, offset);
                        if (slope > 0.0f) {
                            turn_about(&arm->f0, arm->f0, view->f20, -0.017453292f);
                        } else {
                            turn_about(&arm->f0, arm->f0, view->f20, 0.017453292f);
                        }
                    }
                }
            }
        }
    }
    if (sweep->f4E == 0) {
        if (camera_arm_sweep_collision(camera)) {
            pushed = 1;
        }
        if (func_L00_0058D4D0(camera)) {
            pushed = 1;
        }
    }
    if (camera_arm_resolve_walls(camera)) {
        pushed = 1;
    }
    distance = arm->f2C;
    if (distance - sweep->f30 < 1.5f) {
        sweep->f34 = 1667;
        sweep->f30 = distance - 1.5f;
    }
    if (player->f54 != 0 && (*(s16 *)(player->f54 + 0x86) == 4 || *(s16 *)(player->f54 + 0x86) == 0x51)) {
        if (player->f464 < 8) {
            sweep->f34 = 1417;
        }
    }
    if (sweep->f3A != 0
        || (!pushed && ((sweep->f34 > 0 && sweep->f34 < 1667) || (hero->f134->f100 < 0.3f && hero->f134->f104 < 0.3f)))) {
        f32 near;

        if (timer_tick_short(&sweep->f34)) {
            sweep->f3A = 0;
        }
        if (sweep->f3A != 0) {
            if (timer_tick_short(&sweep->f34)) {
                sweep->f3A = 0;
            }
        }
        near = 1.0f - (arm->f2C - sweep->f30) / arm->f2C;
        sweep->f30 = math_lerp_cosine(0.0f, sweep->f30, (f32)sweep->f34 / 1667.0f - near * near);
    } else {
        if (sweep->f34 > 1667) {
            timer_tick_short(&sweep->f34);
        } else {
            sweep->f34 = 1667;
        }
    }
    arm->f0 = vu0_resize_copy(arm->f0, arm->f2C - sweep->f30);
    flags = D_L00_002221D8;
    target = vu0_add_xyz(arm->f0, point->f50);
    added = 0;
    if (!(flags[camera->f94] & 0x20)) {
        flags[camera->f94] |= 0x20;
        added = 1;
    }
    if (hero->f100 != 0x31 && hero->f100 != 0x68 && hero->f100 != 0x76 && sweep->f4E == 0
        && coll_test_line(&point->f50, &target, D_L00_002221D8[camera->f94], hero->fF0, 0)
        && !point_is_inside_shape(&coll_hit_point)) {
        if (++sweep->f4C >= 25) {
            camera_reset(camera->f94, 1);
        }
    } else {
        sweep->f4C = 0;
    }
    {
        vu0_q end = target;

        distance = length(vu0_sub_xyz(camera->f30, end));
    }
    back = vu0_sub_xyz(camera->f30, point->f50);
    back = unit_of(back);
    if ((30.0f < distance && player->f464 >= 9)
        || ({
            s64 cut = 0;

            if (!hero->f12B && hero->f11C > 0 && dot(back, hero->f80) > 0.0f && distance < 20.0f) {
                s32 hit = coll_test_line(&camera->f30, &target, D_L00_002221D8[camera->f94], hero->fF0, 0) != 0;

                cut = hit;
            }
            cut & 0xFF;
        })) {
        camera_reset(camera->f94, 0);
    }
    if (added) {
        D_L00_002221D8[camera->f94] &= ~0x20;
    }
    __asm__("" : : : "$30"); /* FAKEMATCH: the same for $fp: the compiler keeps one register_precision a function, and a clobber counts as 128 bits. */
    for (j = 0; j < hidden; j++) {
        D_L00_003E4B90[j]->f98 = D_L00_003E4B90[j]->f24->f10;
    }
}
