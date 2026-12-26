/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q bounding_sphere;
    u8 pad10[0x20 - 0x10];
    u8 state;
    u8 pad21[0xAC - 0x21];
    void *pvars;
} Moby;

typedef struct {
    u8 pad0[0x6C];
    Moby *f6C;
} ShotVars;

typedef struct {
    u8 pad0[0x5C];
    Moby *f5C;
} Part;

typedef struct {
    vu0_q point;
    vu0_q f10;
    Moby *moby;
} LineHit;

extern LineHit shot_line_hit_list[];
extern Moby *sphere_hit_mobys[];
extern vu0_q shot_line_hit_points[];
extern Moby *shot_line_hit_mobys[];

extern s32 coll_test_sphere(vu0_q *, f32, s32, Moby *, void *);
extern s32 moby_is_skipped_by_shots(Moby *);
extern f32 segment_point_distance_sq(vu0_q, vu0_q, vu0_q, vu0_q *);
extern Part *moby_get_motion_vars(Moby *);
extern s32 coll_test_line_mobys(vu0_q *, vu0_q *, s32, Moby *, s32, LineHit *);

/* The length of a vector. */
static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];

    return vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved);
}

/* The vector from a to b. */
static __inline__ vu0_q between(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*b, *a);
}

/* v with its w scaled by k. */
static __inline__ vu0_q scale_w(vu0_q v, vu0_q k) {
    __asm__("vmulx.w %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

/* The bounding sphere of a moby, its radius in w. */
static __inline__ vu0_q sphere_of(const Moby *moby) {
    vu0_q sphere = moby->bounding_sphere;

    sphere = vu0_scale_xyz(sphere, vu0_lit_x(0.0009765625f));
    return scale_w(sphere, vu0_lit_x(0.0009765625f));
}

/* Lists up to ten mobys that a segment touches, each with its closest point on the segment, and returns their number.
 * The search for a moby that the list already has changes nothing: its continue only ends a step of the search. */
s32 shot_find_mobys_on_line(Moby *moby, vu0_q from, vu0_q to) {
    ShotVars *vars = moby->pvars;
    s32 found;
    s32 count;
    s32 i;
    s32 k;
    s32 j;
    LineHit *line_hits;
    f32 radius;
    vu0_q sphere = vu0_scale_xyz(between(&from, &to), vu0_lit_x(0.5f));

    radius = vu0_read_x(length(sphere));
    sphere = vu0_add_xyz(sphere, from);
    count = coll_test_sphere(&sphere, radius, 0x81, moby, NULL);
    found = 0;
    for (i = 0; i < count; i++) {
        Moby *target = sphere_hit_mobys[i];

        if (!moby_is_skipped_by_shots(target) && found < 10) {
            vu0_q nearest;
            f32 size;
            f32 reach;
            f32 distance;
            Part *part;

            sphere = sphere_of(target);
            size = vec_w(sphere);
            reach = size * size;
            distance = segment_point_distance_sq(sphere, from, to, &nearest);
            part = moby_get_motion_vars(target);
            if (part != NULL && part->f5C != NULL && part->f5C->state != 0xFE && part->f5C->state != 0xFD) {
                vu0_q other;
                f32 second;
                f32 d;

                sphere = sphere_of(part->f5C);
                size = vec_w(sphere) * 0.3f;
                second = size * size;
                d = segment_point_distance_sq(sphere, from, to, &other);
                if (d < distance) {
                    reach = second;
                    distance = d;
                    nearest = other;
                }
            }
            if (distance <= reach) {
                shot_line_hit_mobys[found] = target;
                shot_line_hit_points[found] = nearest;
                found++;
            }
        }
    }
    line_hits = shot_line_hit_list;
    count = coll_test_line_mobys(&from, &to, 0, vars->f6C, 0, line_hits);
    for (k = 0; k < count; k++) {
        Moby *target = line_hits[k].moby;

        if (!moby_is_skipped_by_shots(target) && found < 10) {
            for (j = 0; j < found; j++) {
                if (shot_line_hit_mobys[j] == target) {
                    continue;
                }
            }
            shot_line_hit_mobys[found] = target;
            shot_line_hit_points[found] = line_hits[k].point;
            found++;
        }
    }
    return found;
}
