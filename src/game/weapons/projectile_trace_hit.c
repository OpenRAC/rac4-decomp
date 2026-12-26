/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xE0];
} Moby;

typedef struct {
    u8 pad0[0x2F8];
    s16 f2F8;
    u8 pad2FA[0x22D2];
    s32 state;
    u8 pad25D0[0x940];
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
extern s32 D_0021EE28, D_0021EE2C;
extern CollisionHit coll_hit;
extern vu0_q projectile_trace_hero_normals[][15];
extern s32 projectile_trace_hit_counts[];

extern Hero *local_hero_get(s32);
extern s32 projectile_path_alloc(Moby *, vu0_q *, void *, f32, f32, f32);
extern void projectile_path_follow_ground(s32, vu0_q *, s32, s32);
extern void projectile_path_release(s32);
extern void projectile_offset_down(vu0_q *, vu0_q *, f32);
extern s32 timer_tick(s32 *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);

static inline void scale(vu0_q *out, const vu0_q *in, vu0_q by) {
    *out = vu0_scale_xyz(*in, by);
}

static inline void add_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

static inline f32 distance(const f32 *a, const f32 *b) {
    return fabs_asm(*a - *b);
}

/* Scales v to length 1; a zero vector stays zero. */
static inline void normalize(vu0_q *v, vu0_q *saved) {
    s32 acc;

    vu0_normalize_sum_in(v, saved, vu0_sum_acc(vu0_mul(*v, *v), vu0_ones(), acc));
}

/* in scaled to length 1; a zero vector stays zero. */
static inline void unit_to(vu0_q *out, const vu0_q *in, vu0_q *saved) {
    s32 acc;

    *out = *in;
    vu0_normalize_sum_in(out, saved, vu0_sum_acc(vu0_mul(*out, *out), vu0_ones(), acc));
}

s32 projectile_trace_hit(f32 step, Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 *out_field, s32 *out_material,
                  Hero *hero, vu0_q *normals, s32 size, s32 *count) STACK_ARGS;

/* Flies a projectile from a start along dir and tests its path for a hit, ten steps at a time. On a hit it returns 1, with the point,
 * a little in front of the surface, in out, and the surface's direction in normal. The last size directions go round in normals (the
 * hero's own list of 15 when the caller gives none), and normal gets their average. */
s32 projectile_trace_hit(f32 step, Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 *out_field, s32 *out_material,
                  Hero *hero, vu0_q *normals, s32 size, s32 *count) {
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
    vu0_q next, offset;

    if (hero == 0) {
        hero = local_hero_get(0);
    }
    result = 0;
    if (hero->state == 0x71 || game_state != 0) {
        return 0;
    }
    owner.position = from->q;
    path = projectile_path_alloc(&owner, 0, 0, 1.0f, 1.0f, 1.0f);
    velocity.q = *dir;
    start.q = from->q;
    position.q = start.q;
    timer = 300;
    while (timer_tick(&timer) == 0) {
        start.q = position.q;
        for (j = 0; j < 10; j++) {
            projectile_path_follow_ground(path, &velocity.q, 0, 0);
            add_to(&next, &position.q, &velocity.q);
            position.q = next;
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
                goto done;
            }
        }
        if (D_0021EE28 == 0 && D_0021EE2C == 0 && hero->f2F8 == 0) {
            f32 high = vu0_lane_z(from->q);
            f32 low = vu0_lane_z(position.q);

            if (distance(&high, &low) > 20.0f) {
                timer = 0;
                break;
            }
        }
    }
done:
    if (timer != 0) {
        scale(&facing, &coll_hit.normal, vu0_const_x(0x3A800000));
        normalize(&facing, saved);
        *normal = facing;
        if (out_field != 0) {
            *out_field = coll_hit.f18;
        }
        result = 1;
        scale(&offset, normal, vu0_const_x(0x3E4CCCCD));
        add_to(out, out, &offset);
    }
    slot = hero->player_index;
    if (normals == 0) {
        normals = projectile_trace_hero_normals[slot];
    }
    if (size == 0) {
        size = 15;
    }
    if (count == 0) {
        count = &projectile_trace_hit_counts[slot];
    }
    ++*count;
    normals[*count % size] = *normal;
    sum = vu0_zero_r();
    for (k = 0; k < size; k++) {
        sum = vu0_add_xyz(sum, normals[k]);
    }
    unit_to(&average, &sum, saved);
    *normal = average;
    projectile_path_release(path);
    return result;
}
