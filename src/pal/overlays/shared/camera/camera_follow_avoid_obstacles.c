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
    vu0_q position;
    s32 f20;
    Kind *class_data;
    u8 pad28[0x70];
    s32 collision;
    u8 pad9C[0x20];
    s16 class_id;
} Moby;

typedef struct {
    u8 pad00[0x50];
    vu0_q pivot;
} CameraLookPoint;

typedef struct {
    vu0_q offset;
    u8 pad10[0x1C];
    f32 distance;
} CameraArm;

typedef struct {
    u8 pad00[0x30];
    f32 shortening;
    s16 hold_timer;
    s16 f36;
    s16 f38;
    s16 f3A;
    u8 pad3C[0x10];
    s16 f4C;
    s16 f4E;
} CameraSweep;

typedef struct {
    u8 pad00[0x30];
    vu0_q position;
    u8 pad40[0x30];
    u8 *follow_data;
    u8 pad74[0x20];
    s32 player_index;
} Camera;

typedef struct {
    u8 pad00[0x100];
    f32 f100;
    f32 f104;
} PadState;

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
    PadState *f134;
} Hero;

typedef struct {
    u8 pad00[0x20];
    vu0_q up;
    vu0_q f30;
} PlayerCameraBasis;

typedef struct {
    vu0_q f0;
    u8 pad10[0x44];
    u8 *f54;
    u8 pad58[0x40C];
    s32 f464;
    u8 pad468[0x8];
} Player;

extern Player mp_players_pal[];
extern s32 camera_collision_flags[2];
extern f32 D_L00_00222088;
extern Moby *D_L01_00247900[];
extern Moby *camera_follow_hidden_mobys[];
extern vu0_q coll_hit_point;

s32 coll_test_sphere(vu0_q *, s32, void *, s32, f32);
void camera_follow_set_sweep_params(s32, f32, f32, f32);
s32 moby_has_collision(Moby *);
f32 fast_asin(f32);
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
void camera_follow_avoid_obstacles(Camera *camera) __attribute__((register_precision(s7, 128)));

/* Keeps the follow camera out of obstacles: turns off the collision of most objects near the arm
   (and restores it at the end), swings the arm away from the classes that stay solid, runs the
   sweeps along the arm and eases the pull-in back out. Resets the camera when the view along the
   arm stays blocked for 25 frames or the camera is left too far behind. */
void camera_follow_avoid_obstacles(Camera *camera) {
    vu0_q middle, side, across, target, back;
    u8 *follow = camera->follow_data;
    Player *player = &mp_players_pal[camera->player_index];
    Hero *hero = (Hero *)((u8 *)player + 0x150);
    CameraArm *arm = (CameraArm *)(follow + 0x180);
    CameraLookPoint *point = (CameraLookPoint *)(follow + 0x60);
    CameraSweep *sweep = (CameraSweep *)(follow + 0x210);
    PlayerCameraBasis *view = (PlayerCameraBasis *)((u8 *)player + 0x60);
    s32 pushed = 0;
    s32 count;
    s32 hidden = 0;
    s32 i, j, added;
    s32 *flags;
    f32 distance;

    middle = vu0_lerp_xyz(point->pivot, player->f0, vu0_const_x(0x3F000000));
    count = coll_test_sphere(&middle, 1, hero->fF0, 0, (arm->distance - sweep->shortening + 1.5f) * 0.5f);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            Moby *moby = D_L01_00247900[i];

            if (moby->class_id == 0x191F || moby->class_id == 0x1920) {
                camera_follow_set_sweep_params(camera->player_index, -1.0f, -1.0f, D_L00_00222088);
            }
            if (moby->collision != 0 && (!moby_has_collision(moby) || moby->class_id == 0xB6B)) {
                if (moby->class_id != 0x477 && moby->class_id != 0xB && moby->class_id != 0x1AD6 && moby->class_id != 0x1ADA
                    && moby->class_id != 0x1944 && moby->class_id != 0x18DE && moby->class_id != 0x1F89 && moby->class_id != 0x1CAA
                    && moby->class_id != 0x109E && moby->class_id != 0x109F && moby->class_id != 0x253A) {
                    camera_follow_hidden_mobys[hidden++] = moby;
                    moby->collision = 0;
                } else {
                    vu0_q offset = vu0_sub_xyz(moby->position, point->pivot);
                    f32 slope = dot(view->f30, offset);

                    side = vu0_sub_xyz(offset, vu0_scale_xyz(view->f30, vu0_float_x(slope)));
                    side = unit_of(side);
                    slope = dot(side, arm->offset) / (arm->distance - sweep->shortening);
                    if (fabs_asm(1.5707964f - fast_asin(slope)) < 0.43633232f) {
                        across = vu0_cross_xyz(arm->offset, view->f30, arm->offset);
                        across = unit_of(across);
                        slope = dot(across, offset);
                        if (slope > 0.0f) {
                            turn_about(&arm->offset, arm->offset, view->up, -0.017453292f);
                        } else {
                            turn_about(&arm->offset, arm->offset, view->up, 0.017453292f);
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
    distance = arm->distance;
    if (distance - sweep->shortening < 1.5f) {
        sweep->hold_timer = 1667;
        sweep->shortening = distance - 1.5f;
    }
    if (player->f54 != 0 && (*(s16 *)(player->f54 + 0x86) == 4 || *(s16 *)(player->f54 + 0x86) == 0x51)) {
        if (player->f464 < 8) {
            sweep->hold_timer = 1417;
        }
    }
    if (sweep->f3A != 0
        || (!pushed && ((sweep->hold_timer > 0 && sweep->hold_timer < 1667) || (hero->f134->f100 < 0.3f && hero->f134->f104 < 0.3f)))) {
        f32 near;

        if (timer_tick_short(&sweep->hold_timer)) {
            sweep->f3A = 0;
        }
        if (sweep->f3A != 0) {
            if (timer_tick_short(&sweep->hold_timer)) {
                sweep->f3A = 0;
            }
        }
        near = 1.0f - (arm->distance - sweep->shortening) / arm->distance;
        sweep->shortening = math_lerp_cosine(0.0f, sweep->shortening, (f32)sweep->hold_timer / 1667.0f - near * near);
    } else {
        if (sweep->hold_timer > 1667) {
            timer_tick_short(&sweep->hold_timer);
        } else {
            sweep->hold_timer = 1667;
        }
    }
    arm->offset = vu0_resize_copy(arm->offset, arm->distance - sweep->shortening);
    flags = camera_collision_flags;
    target = vu0_add_xyz(arm->offset, point->pivot);
    added = 0;
    if (!(flags[camera->player_index] & 0x20)) {
        flags[camera->player_index] |= 0x20;
        added = 1;
    }
    if (hero->f100 != 0x31 && hero->f100 != 0x68 && hero->f100 != 0x76 && sweep->f4E == 0
        && coll_test_line(&point->pivot, &target, camera_collision_flags[camera->player_index], hero->fF0, 0)
        && !point_is_inside_shape(&coll_hit_point)) {
        if (++sweep->f4C >= 25) {
            camera_reset(camera->player_index, 1);
        }
    } else {
        sweep->f4C = 0;
    }
    {
        vu0_q end = target;

        distance = length(vu0_sub_xyz(camera->position, end));
    }
    back = vu0_sub_xyz(camera->position, point->pivot);
    back = unit_of(back);
    if ((30.0f < distance && player->f464 >= 9)
        || ({
            s64 cut = 0;

            if (!hero->f12B && hero->f11C > 0 && dot(back, hero->f80) > 0.0f && distance < 20.0f) {
                s32 hit = coll_test_line(&camera->position, &target, camera_collision_flags[camera->player_index], hero->fF0, 0) != 0;

                cut = hit;
            }
            cut & 0xFF;
        })) {
        camera_reset(camera->player_index, 0);
    }
    if (added) {
        camera_collision_flags[camera->player_index] &= ~0x20;
    }
    __asm__("" : : : "$30"); /* FAKEMATCH: the same for $fp: the compiler keeps one register_precision a function, and a clobber counts as 128 bits. */
    for (j = 0; j < hidden; j++) {
        camera_follow_hidden_mobys[j]->collision = camera_follow_hidden_mobys[j]->class_data->f10;
    }
}
