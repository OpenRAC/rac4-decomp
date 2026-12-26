/* cflags: @divpad -mvu0-use-vf0-vf2 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby Moby;
struct Moby {
    u8 pad0[0xC];
    f32 bounding_radius;
    vu0_q position;
    u8 pad20[0xB8 - 0x20];
    Moby *parent;
};

/* A place with a radius in w. The two ends of bone n are balls n * 2 and n * 2 + 1. */
typedef union {
    vu0_q q;
    f32 f[4];
} Ball;

typedef struct {
    u8 pad0[0xC];
    s32 extra_count;
    s32 bone_total;
    f32 total_volume;
    f32 radius;
    f32 height;
    s32 bone_count;
    f32 volume;
    f32 own_radius;
    f32 own_height;
    s32 kept_count;
    u8 pad34[4];
    Moby *extras[2];
    u8 pad40[0x10];
    s32 extra_bone_counts[2];
    f32 extra_volumes[2];
    f32 extra_radii[2];
    f32 extra_heights[2];
    Ball kept_points[12];
    struct { f32 length; s32 pad[3]; } bone_volumes[1];
} BoneEffectVars;

extern s32 moby_collect_volumes(Moby *, void *);
extern f32 rand_range(f32, f32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 lerp_float(f32, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern s32 bone_effect_spawn_glow_piece(vu0_q, vu0_q, s32, s32, f32);

/* A product of its own, not folded with the next one. */
static __inline__ f32 times(f32 a, f32 b) {
    return a * b;
}

/* The square of the length of the x and y parts of a vector. */
static __inline__ f32 flat_square(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_square(v));
    return vu0_read_x(saved[0]);
}

/* Stores a place as seen from a middle. */
static __inline__ void seen_from(vu0_q *out, const vu0_q *middle, vu0_q place) {
    *out = vu0_sub_xyz(place, *middle);
}

/* Gives a ball its radius. */
static __inline__ void set_size(Ball *ball, f32 size) {
    ball->q = vu0_set_w(ball->q, vu0_w_float(size));
}

/* Runs the empty constructor of n vectors. */
static __inline__ void construct(s32 n) {
    s32 left;

    for (left = n - 1; left != -1; left--) {
    }
}

/* The reach (squared, over the ground) and the rise that a ball needs around a middle. at is the middle again: here it is a
 * copy that stays in a register. */
static __inline__ void measure_copy(f32 *reach, f32 *rise, const Ball *ball, f32 size, vu0_q middle, const vu0_q *at) {
    *reach = flat_square(vu0_sub_xyz(ball->q, middle)) + size * size;
    *rise = fabs_asm(vu0_lane_z(ball->q) - vec_z(*at)) + size;
}

/* The same with at in memory. */
static __inline__ void measure_from(f32 *reach, f32 *rise, const Ball *ball, f32 size, vu0_q middle, vu0_q at) {
    *reach = flat_square(vu0_sub_xyz(ball->q, middle)) + size * size;
    *rise = fabs_asm(vu0_lane_z(ball->q) - vu0_lane_z(at)) + size;
}

/* The same for one middle. */
static __inline__ void measure(f32 *reach, f32 *rise, const Ball *ball, f32 size, vu0_q middle) {
    measure_copy(reach, rise, ball, size, middle, &middle);
}

/* The greater of two numbers. */
static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Throws pieces from random places along the bones of an object, count pairs of them, and keeps half of the places for the next
 * time; measures the reach and height of the object on the way. Later calls throw the places that were kept. */
void bone_effect_emit_pieces(Moby *moby, BoneEffectVars *vars, vu0_q *velocity, s32 count, s32 glow, s32 color) {
    Ball points[24];
    vu0_q center = moby->parent->position;
    s32 i;
    f32 size;
    f32 step, at, pos, base, radius, height, reach, rise;
    Ball *balls = (Ball *)0x70000000;
    s32 section, bone, index, n;
    s32 loaded, bones, start;

    if (vars->kept_count) {
        s32 i;

        size = times(moby->bounding_radius, 0.0009765625f);
        size = times(size, 0.3f);
        for (i = 0; i < vars->kept_count; i++) {
            if ((bone_effect_spawn_glow_piece(vu0_add_xyz(vars->kept_points[i].q, center), *velocity, glow, color, size) ^ 1) & 0xFF) {
                vars->kept_count = 0;
                return;
            }
        }
        vars->kept_count = 0;
        return;
    }
    count *= 2;
    construct(24);
    step = vars->total_volume / count;
    pos = 0.0f;
    base = pos;
    bone = 0;
    start = 0;
    section = -1;
    loaded = 0;
    for (i = 0; i < count && bone < vars->bone_total && section < vars->extra_count; i++) {
        at = i * step + rand_range(0.0f, step);
        for (; bone < vars->bone_total; bone++) {
            f32 end;

            if (section < 0) {
                end = base + vars->volume;
                if (end < at) {
                    pos = end;
                    base = pos;
                    bone = start + vars->bone_count;
                    section++;
                    loaded = 0;
                    start = bone;
                    continue;
                }
            } else {
                end = base + vars->extra_volumes[section];
                if (end < at) {
                    pos = end;
                    base = pos;
                    bone = start + vars->extra_bone_counts[section];
                    section++;
                    loaded = 0;
                    start = bone;
                    continue;
                }
                if (vars->extras[section] == 0) {
                    pos = end;
                    base = pos;
                    bone = start + vars->extra_bone_counts[section];
                    section++;
                    loaded = 0;
                    start = bone;
                    i -= bone < vars->bone_total;
                    break;
                }
            }
            if (!loaded) {
                if (section < 0) {
                    bones = moby_collect_volumes(moby->parent, (Ball *)0x70000000);
                } else {
                    bones = moby_collect_volumes(vars->extras[section], (Ball *)0x70000000);
                }
                height = 0.0f;
                loaded = 1;
                radius = height;
            }
            for (index = bone - start; index < bones; index++) {
                end = pos + vars->bone_volumes[bone].length;
                if (end < at) {
                    pos = end;
                    bone++;
                } else {
                    Ball *tip = &balls[index * 2 + 1];
                    f32 b = vu0_lane_w(tip->q);
                    f32 a = vu0_lane_w(tip[-1].q);
                    f32 t = 1.0f;
                    Ball *ball = &balls[index * 2];

                    if (b == 0.0f) {
                        size = a;
                        vector_random_speed(&points[i].q, 0.0f, size);
                        points[i].q = vu0_add_xyz(points[i].q, tip[-1].q);
                        measure_from(&reach, &rise, &tip[-1], size, center, center);
                        radius = larger(radius, reach);
                        height = larger(height, rise);
                    } else {
                        vu0_q place;
                        vu0_q middle = center;

                        t = rand_range(0.0f, t);
                        place = vector_lerp(ball->q, tip->q, t);
                        size = lerp_float(a, b, t);
                        vector_random_speed(&points[i].q, 0.0f, size);
                        points[i].q = vu0_add_xyz(points[i].q, place);
                        measure_copy(&reach, &rise, ball, a, center, &middle);
                        radius = larger(radius, reach);
                        height = larger(height, rise);
                        measure_from(&reach, &rise, tip, b, middle, center);
                        radius = larger(radius, reach);
                        height = larger(height, rise);
                    }
                    set_size(&points[i], size);
                    break;
                }
            }
            for (; index < bones; index++) {
                Ball *tip = &balls[index * 2 + 1];
                vu0_q place = tip[-1].q;
                f32 b = tip->f[3];
                f32 a = vec_w(place);

                if (b == 0.0f) {
                    measure(&reach, &rise, &tip[-1], a, center);
                    radius = larger(radius, reach);
                    height = larger(height, rise);
                } else {
                    measure(&reach, &rise, &tip[-1], a, center);
                    radius = larger(radius, reach);
                    height = larger(height, rise);
                    measure(&reach, &rise, tip, b, center);
                    radius = larger(radius, reach);
                    height = larger(height, rise);
                }
            }
            if (section < 0) {
                vars->own_radius = radius;
                vars->own_height = height;
            } else {
                vars->extra_radii[section] = radius;
                vars->extra_heights[section] = height;
            }
            break;
        }
        if (bone == vars->bone_total) {
            break;
        }
    }
    count = i;
    vars->radius = vars->own_radius;
    vars->height = vars->own_height;
    for (n = 0; n < vars->extra_count; n++) {
        vars->radius = vars->radius < vars->extra_radii[n] ? vars->extra_radii[n] : vars->radius;
        vars->height = vars->height < vars->extra_heights[n] ? vars->extra_heights[n] : vars->height;
    }
    vars->kept_count = 0;
    for (i = 0; i < count; i += 2) {
        vu0_q middle = center;

        seen_from(&vars->kept_points[vars->kept_count].q, &middle, points[i].q);
        vars->kept_count++;
    }
    size = times(moby->bounding_radius, 0.0009765625f);
    size = times(size, 0.3f);
    for (i = 1; i < count; i += 2) {
        if ((bone_effect_spawn_glow_piece(points[i].q, *velocity, glow, color, size) ^ 1) & 0xFF) {
            return;
        }
    }
}
