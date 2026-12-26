/* cflags: @divpad -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x70];
    u8 *follow_data;
    u8 pad74[0x20];
    s32 player_index;
} Camera;

typedef struct {
    u8 pad00[0x90];
    vu0_q f90;
    u8 padA0[0x470 - 0xA0];
} Player;

typedef struct {
    u8 pad00[0xF0];
    s32 fF0;
    u8 padF4[0x37];
    u8 f12B;
    u8 pad12C[0x8];
    u8 *f134;
} Hero;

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
    u8 pad36[0x6];
    f32 radius_scale;
    f32 f40;
    f32 radius_step;
} CameraSweep;

extern Player mp_players_pal[];
extern s32 camera_arm_blocked_flags[2];
extern s32 current_level_l00;
extern vu0_q coll_hit_point;

s32 point_is_inside_shape(vu0_q *);
s32 coll_sphere_push(vu0_q *, s32, s32, f32);
s32 camera_hit_opposes_arm(Camera *, s32, vu0_q *, f32);
s32 camera_push_away_from_walls(Camera *, vu0_q *, s32, f32, f32);

static __inline__ vu0_q unit_address_first(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    *unit = v;
    vu0_normalize(unit);
    return r;
}

/* The same direction with length 1; the second makes the address of its copy first. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 size(const CameraSweep *sweep) {
    return sweep->f40;
}

/* a less b, as a whole number. */
static __inline__ s32 less(f32 a, f32 b) {
    b = a - b;
    return (s32)b;
}

/* Sweeps a growing sphere along the camera arm and bends the arm where geometry pushes the
   sphere; pulls the arm in a little while it turns into a wall. Returns 1 if the arm changed. */
s32 camera_arm_sweep_collision(Camera *camera) {
    vu0_q direction, probe, start;
    u8 *follow;
    CameraArm *arm;
    CameraSweep *sweep;
    Player *player;
    Hero *hero;
    CameraLookPoint *point;
    s32 moved = 0;
    s32 added;
    s32 i;
    f32 radius, travelled;

    follow = camera->follow_data;
    point = (CameraLookPoint *)(follow + 0x60);
    arm = (CameraArm *)(follow + 0x180);
    start = arm->offset;
    sweep = (CameraSweep *)(follow + 0x210);
    player = &mp_players_pal[camera->player_index];
    travelled = 0.0f;
    probe = *(vu0_q *)(follow + 0xB0);
    hero = (Hero *)((u8 *)player + 0x150);
    radius = 0.35f;
    direction = unit(start);
    added = 0;
    if (current_level_l00 == 0x30 || current_level_l00 == 0x1C) {
        if (!(camera_arm_blocked_flags[camera->player_index] & 0x20)) {
            added = 1;
            camera_arm_blocked_flags[camera->player_index] |= 0x20;
        }
    }
    for (i = 0; i < less(size(sweep), 1.0f); i++) {
        if (i > 0 && point_is_inside_shape(&probe) == 0
            && coll_sphere_push(&probe, camera_arm_blocked_flags[camera->player_index], hero->fF0, radius) != 0
            && camera_hit_opposes_arm(camera, i, &probe, radius) == 0) {
            vu0_q step, old;

            step = coll_hit_point;
            old = probe;
            if (camera_push_away_from_walls(camera, &probe, i, travelled, radius) != 0) {
                moved = 1;
                if (hero->f12B != 2 && fabs_asm(*(f32 *)(hero->f134 + 0x100)) > 0.05f) {
                    vu0_q delta = vu0_sub_xyz(step, old);

                    delta = unit(delta);
                    if (fabs_asm(dot(player->f90, delta)) < 0.75f) {
                        sweep->hold_timer = 0x719;
                        sweep->shortening += 0.09f;
                        if (arm->distance - sweep->shortening < 0.2f) {
                            sweep->shortening = arm->distance - 0.2f;
                        }
                    }
                }
                arm->offset = vu0_resize_copy(vu0_sub_xyz(probe, point->pivot), arm->distance - sweep->shortening);
                direction = unit_address_first(arm->offset);
            }
        }
        radius += sweep->radius_step * sweep->radius_scale;
        travelled += radius;
        probe = vu0_add_xyz(probe, vu0_scale_xyz(direction, vu0_float_x(radius * ((arm->distance - sweep->shortening) / arm->distance))));
    }
    if (current_level_l00 == 0x30 || current_level_l00 == 0x1C) {
        if (added) {
            camera_arm_blocked_flags[camera->player_index] &= ~0x20;
        }
    }
    return moved;
}
