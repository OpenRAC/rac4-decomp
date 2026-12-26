/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q place;
    u8 pad10[0x10];
    vu0_q normal;
} Contact;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad00[0x14];
    f32 depth;
} Vars;

extern Contact collision_hit_point;
extern vu0_q coll_normal;

extern f32 walker_get_ride_margin(Moby *, Vars *);
extern s32 walker_trace_first_hit(vu0_q, vu0_q);
extern f32 walker_ground_height(vu0_q, s32 *, f32);
extern s32 walker_surface_is_safe(s32);
extern s32 timer_tick(s32 *);

/* A vector with a new length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* The part t of a way. */
static __inline__ vu0_q part_of(vu0_q way, f32 t) {
    return vu0_scale_xyz(way, vu0_float_x(t));
}

/* The x of a sum, which is also kept in a slot. */
static __inline__ f32 stored_x(vu0_q sum) {
    vu0_q saved[1];

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ f32 root_of(vu0_q sum) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The scalar product of two vectors, and the length of one. */
#define dot_by(a, b, acc) stored_x(vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc))
#define length_by(v, acc) root_of(vu0_sum_acc(vu0_square(v), vu0_ones(), acc))

/* Moves the wanted place of an object to one that it can reach: along a wall that is in the way, and back towards the
   object where the ground is too deep. */
void walker_clip_foot_target(Moby *moby, Vars *vars, vu0_q *wanted) {
    s32 surface;
    s32 timer;
    vu0_q target, goal, from, way, hit, position;
    f32 max_drop, ground;
    s32 i;

    position = moby->position;
    goal = vu0_max_z(*wanted, vu0_float_x(vec_z(position)));
    target = goal;
    from = vu0_copy_z(position, target);
    max_drop = walker_get_ride_margin(moby, vars) - 0.5f;
    timer = 0;
    if (walker_trace_first_hit(from, target)) {
        vu0_q slide, across, back;
        s32 acc;

        across = vu0_sub_xyz(target, from);
        back = vu0_copy(across);
        hit = vu0_add_xyz(vu0_resize_own(back, -0.1f), collision_hit_point.place);
        vu0_normalize(&collision_hit_point.normal);
        slide = vu0_copy(across);
        slide = vu0_sub_xyz(slide, vu0_scale_xyz(coll_normal, vu0_float_x(dot_by(across, coll_normal, acc))));
        target = vu0_add_xyz(resized(slide, length_by(vu0_sub_xyz(goal, hit), acc)), hit);
        if (walker_trace_first_hit(hit, target)) {
            /* FAKEMATCH: no instruction, one more use of hit. global-alloc ranks hit (5 uses in 57 insns, .175) just behind
             * the copy in the resize of slide (3 in 16, .188) and gives it $vf7; the disc has them the other way round. */
            __asm__("" : "=j"(hit) : "0"(hit));
            back = vu0_sub_xyz(target, hit);
            target = vu0_add_xyz(resized(back, -0.1f), collision_hit_point.place);
        }
    }
    *wanted = target;
    ground = walker_ground_height(target, &surface, 1.5f);
    if (walker_surface_is_safe(surface) == 0) {
        timer = 1;
        ground = 0.0f;
    }
    if (vars->depth - ground < max_drop) {
        vu0_normalize(&coll_normal);
        if (vu0_lane_z(coll_normal) > 0.6f) {
            return;
        }
    }
    way = vu0_sub_xyz(target, from);
    for (i = 1; i < 4; i++) {
        vu0_q place, at;

        position = moby->position;
        place = position;
        vu0_add_onto(place, part_of(way, 1.0f - i * 0.25f));
        at = place;
        /* FAKEMATCH: no instruction; hides that place equals at. The disc keeps both, at in $s0 and place in $vf2 with a save
         * round the calls; the second cse pass knows that they are equal and drops the copy. */
        __asm__("" : "=j"(place) : "0"(place));
        ground = walker_ground_height(at, &surface, 1.5f);
        if (walker_surface_is_safe(surface) == 0) {
            if (timer > 0) {
                *wanted = at;
            } else if (timer == 0) {
                timer = 1;
            }
        } else if (vars->depth - ground < max_drop) {
            vu0_normalize(&coll_normal);
            if (vu0_lane_z(coll_normal) > 0.6f) {
                *wanted = at;
                return;
            }
        } else if (timer > 0) {
            *wanted = place;
        }
        if (timer_tick(&timer)) {
            timer = -1;
        }
    }
}
