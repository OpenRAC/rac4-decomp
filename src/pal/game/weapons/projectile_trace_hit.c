/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xE0];
} Moby;

typedef struct {
    u8 pad0[0x2F8];
    s16 f2F8;
    u8 pad2FA[0x25CC - 0x2FA];
    s32 state;
    u8 pad25D0[0x2F10 - 0x25D0];
    s32 player_index;
} Hero;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    vu0_q point;
    vu0_q f30;
    vu0_q normal;
} CollisionHit;

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

extern s32 game_state;
extern s32 D_0021EEA8;
extern s32 D_0021EEAC;
extern CollisionHit coll_hit;
extern vu0_q projectile_trace_hero_normals[][15];
extern s32 projectile_trace_hit_counts[];

extern s32 projectile_path_alloc(Moby *, vu0_q *, void *, f32, f32, f32);
extern void projectile_path_follow_ground(s32, vu0_q *, s32, s32);
extern void projectile_path_release(s32);
extern void projectile_offset_down(vu0_q *, vu0_q *, f32);
extern s32 timer_tick_pal(s32 *);
extern Hero *local_hero_get_pal(s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);

static inline void scale(vu0_q *out, const vu0_q *in, vu0_q by) {
    *out = vu0_scale_xyz(*in, by);
}

static inline void put(vu0_q *to, const vu0_q *v) {
    *to = *v;
}

s32 projectile_trace_hit(Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 *out_field, s32 *out_material,
                  Hero *hero, f32 step, vu0_q *ring, s32 size, s32 *counter) STACK_ARGS;

/* Flies a projectile from `from` along dir, ten steps between two tests, until it hits something. Returns 1 on a hit, with the point in
 * out. normal gets the surface's direction, averaged over the last size calls kept in ring. */
s32 projectile_trace_hit(Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 *out_field, s32 *out_material,
                  Hero *hero, f32 step, vu0_q *ring, s32 size, s32 *counter) {
    Moby owner;
    vu0_q saved[2];
    Vector velocity;
    Vector position;
    Vector start;
    s32 timer;
    vu0_q facing;
    vu0_q average;
    vu0_q sum;
    s32 result;
    s32 path;
    s32 slot;
    s32 j, k;

    if (hero == 0) {
        hero = local_hero_get_pal(0);
    }
    result = 0;
    if (hero->state == 0x71 || game_state != 0) {
        return 0;
    }
    owner.position = from->q;
    path = projectile_path_alloc(&owner, 0, 0, 1.0f, 1.0f, 1.0f);
    velocity.q = *dir;
    start.q = from->q;
    position.q = from->q;
    timer = 250;
    while (timer_tick_pal(&timer) == 0) {
        start.q = position.q;
        for (j = 0; j < 10; j++) {
            projectile_path_follow_ground(path, &velocity.q, 0, 0);
            position.q = vu0_add_xyz(position.q, velocity.q);
            owner.position = position.q;
            projectile_offset_down(&position.q, &velocity.q, step);
        }
        if (coll_test_line(&start.q, &position.q, 0x1002, ignore, 0) != 0) {
            s32 material = collision_hit_material();

            if (coll_hit.f1C > 0 || material != -1) {
                if (out_material != 0) {
                    *out_material = material;
                }
                *out = coll_hit.point;
                break;
            }
        }
        if (D_0021EEA8 == 0 && D_0021EEAC == 0 && hero->f2F8 == 0 &&
            fabs_asm(vu0_lane_z(from->q) - vu0_lane_z(position.q)) > 20.0f) {
            timer = 0;
            break;
        }
    }
    if (timer != 0) {
        scale(&facing, &coll_hit.normal, vu0_const_x(0x3A800000));
        vu0_normalize_in(&facing, saved);
        *normal = facing;
        if (out_field != 0) {
            *out_field = coll_hit.f18;
        }
        result = 1;
        *out = vu0_add_xyz(*out, vu0_scale_xyz(*normal, vu0_const_x(0x3E4CCCCD)));
    }
    slot = hero->player_index;
    if (ring == 0) {
        ring = projectile_trace_hero_normals[slot];
    }
    if (size == 0) {
        size = 15;
    }
    if (counter == 0) {
        counter = &projectile_trace_hit_counts[slot];
    }
    ++*counter;
    put(&ring[*counter % size], normal);
    sum = vu0_zero_r();
    for (k = 0; k < size; k++) {
        vu0_q next = vu0_add_xyz(sum, ring[k]);

        sum = next;
    }
    average = sum;
    vu0_normalize_in(&average, saved);
    *normal = average;
    projectile_path_release(path);
    return result;
}
