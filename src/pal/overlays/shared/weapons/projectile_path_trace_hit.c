/* cflags: @stackargs @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "stack_args.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xE0];
} Moby;

typedef struct {
    u8 pad0[0x2CD0];
    vu0_q view_camera_position;
    u8 pad2CE0[0x230];
    s32 player_index;
} Hero;

typedef struct {
    u8 pad0[0x18];
    s32 hit_moby;
    s32 f1C;
    vu0_q point;
    vu0_q f30;
    vu0_q normal;
} PathTraceResult;

typedef union {
    vu0_q q;
    f32 f[4];
} Vector;

typedef void (*Callback)(s32);

extern s32 game_state;
extern s32 current_level;
extern PathTraceResult trace_result;
extern vu0_q projectile_path_points[][15];
extern s32 projectile_trace_hit_counts[];

extern s32 projectile_path_alloc(Moby *, vu0_q *, void *, f32, f32, f32);
extern void projectile_path_follow_ground(s32, vu0_q *, s32, s32);
extern void projectile_path_release(s32);
extern void projectile_path_back_off_surface(Hero *, vu0_q *, vu0_q *, f32);
extern s32 timer_tick_pal(s32 *);
extern Callback *class_vtable_get_pal(s32, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);

static inline void scale(vu0_q *out, const vu0_q *in, vu0_q by) {
    *out = vu0_scale_xyz(*in, by);
}

static inline void put(vu0_q *to, const vu0_q *v) {
    *to = *v;
}

s32 projectile_path_trace_hit(Hero *hero, Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 keep_end,
                      s32 *out_field, f32 step, s32 *out_material, s32 skip_steps) STACK_ARGS;

/* Flies a projectile from `from` along dir and tests its path for a hit, ten steps at a time. On a hit it returns 1, with the point in
 * out, and the surface's direction, averaged over the hero's last 15 calls, in normal; keep_end_on_miss asks for the last position on a miss. */
s32 projectile_path_trace_hit(Hero *hero, Vector *from, vu0_q *dir, vu0_q *out, vu0_q *normal, void *ignore, s32 keep_end_on_miss,
                      s32 *out_field, f32 step, s32 *out_material, s32 skip_steps) {
    Moby owner;
    vu0_q saved[2];
    Vector velocity;
    Vector position;
    Vector start;
    s32 timer;
    vu0_q facing;
    vu0_q average;
    vu0_q sum;
    s32 result = 0;
    s32 path;
    s32 slot;
    s32 i, j, k;

    if (game_state != 0) {
        return 0;
    }
    owner.position = from->q;
    path = projectile_path_alloc(&owner, 0, 0, 1.0f, 1.0f, 1.0f);
    velocity.q = *dir;
    position.q = from->q;
    start.q = position.q;
    for (i = 0; i < skip_steps; i++) {
        projectile_path_follow_ground(path, &velocity.q, 0, 0);
        position.q = vu0_add_xyz(position.q, velocity.q);
        owner.position = position.q;
        projectile_path_back_off_surface(hero, &position.q, &velocity.q, step);
    }
    timer = 250;
    while (timer_tick_pal(&timer) == 0) {
        s32 flags;
        Callback *callback;

        start.q = position.q;
        for (j = 0; j < 10; j++) {
            projectile_path_follow_ground(path, &velocity.q, 0, 0);
            position.q = vu0_add_xyz(position.q, velocity.q);
            owner.position = position.q;
            projectile_path_back_off_surface(hero, &position.q, &velocity.q, step);
        }
        flags = 0x1000;
        if (current_level == 0x30) {
            flags = 0;
        }
        callback = class_vtable_get_pal(0x260A, 0, 4);
        if (callback != 0) {
            (*callback)(0);
        }
        if (coll_test_line(&start.q, &position.q, flags | 2, ignore, 0) != 0) {
            s32 material = collision_hit_material();

            if (trace_result.f1C > 0 || material != -1) {
                if (out_material != 0) {
                    *out_material = material;
                }
                *out = trace_result.point;
                goto done;
            }
        }
        if (callback != 0) {
            (*callback)(1);
        }
        if (fabs_asm(vu0_lane_z(from->q) - vu0_lane_z(position.q)) > 20.0f) {
            timer = 0;
            break;
        }
    }
done:
    if (timer != 0) {
        scale(normal, &trace_result.normal, vu0_const_x(0x3A800000));
        facing = *normal;
        vu0_normalize_in(&facing, saved);
        *normal = facing;
        if (out_field != 0) {
            *out_field = trace_result.hit_moby;
        }
        start.q = vu0_sub_xyz(*out, hero->view_camera_position);
        start.q = vu0_scale_xyz(start.q, vu0_const_x(0x3F70A3D7));
        result = 1;
        *out = vu0_add_xyz(start.q, hero->view_camera_position);
    } else if (keep_end_on_miss != 0) {
        *out = position.q;
    }
    slot = hero->player_index;
    put(&projectile_path_points[slot][++projectile_trace_hit_counts[slot] % 15], normal);
    sum = vu0_zero_r();
    for (k = 0; k < 15; k++) {
        vu0_q next = vu0_add_xyz(sum, projectile_path_points[slot][k]);

        sum = next;
    }
    put(&average, &sum);
    vu0_normalize_in(&average, saved);
    *normal = average;
    projectile_path_release(path);
    return result;
}
