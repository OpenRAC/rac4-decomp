/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q size[3];
    vu0_q center;
    vu0_q inverse[4];
    f32 radius;
    u8 pad84[0x90 - 0x84];
} Pill;

typedef struct {
    vu0_q size[3];
    vu0_q center;
    vu0_q inverse[4];
} Shape;

typedef struct {
    u8 pad00[0x10];
    s32 kind;
    s32 index;
} Volume;

extern Shape *sound_occluder_shapes;
extern Pill *volume_pills;
extern Shape *volume_spheres;
extern Shape *volume_cylinders;

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(squares, vu0_ones()), saved));
}

/* Joins two pairs of lanes. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The length of a vector on the ground plane. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q squares = vu0_mul(v, v);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(squares), saved));
}

/* The sides of the unit box that a point is outside of, one bit each. */
static __inline__ s32 clip_flags(vu0_q v) {
    s32 flags;

    __asm__("vclipw.xyz %1, $vf0w\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2.ni %0, $vi18" : "=r"(flags) : "j"(v));
    return flags & 0x3F;
}

/* A point in the space of a shape. */
static __inline__ vu0_q to_shape(vu0_q p, const vu0_q *center, const vu0_q *inverse) {
    vu0_q offset = vu0_set_w(vu0_sub_xyz(p, *center), vu0_w_bits(0));

    return vu0_turn(offset, inverse);
}

/* Whether a point of a shape's space is inside the unit cylinder. */
static __inline__ s32 in_cylinder(vu0_q p) {
    s32 inside = 0;

    if (length_xy(p) < 1.0f && vec_z(p) >= -1.0f && vec_z(p) <= 1.0f) {
        inside = 1;
    }
    return inside;
}

/* Whether a point is nearer to a center than a radius. */
static __inline__ s32 is_near(vu0_q p, vu0_q center, f32 radius) {
    f32 far = length_of(vu0_sub_xyz(p, center));
    s32 inside = 1;

    if (!(far < radius)) {
        inside = 0;
    }
    return inside;
}

/* Whether a vector, given by its squares, is shorter than the radius of a pill. */
static __inline__ s32 is_in_radius(vu0_q squares, const Pill *pill) {
    vu0_q saved[2];
    f32 far = vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(squares, vu0_ones()), saved));
    s32 inside = 1;

    if (!(far < pill->radius)) {
        inside = 0;
    }
    return inside;
}

/* Whether a point lies in a volume: a box, a sphere that is wider by radius, a cylinder or a pill. */
s32 volume_contains_point(vu0_q p, Volume *volume, f32 radius) {
    switch (volume->kind) {
    case 3: {
        Shape *shape = &sound_occluder_shapes[volume->index];

        return clip_flags(to_shape(p, &shape->center, shape->inverse)) == 0;
    }
    case 6: {
        Shape *shape = &volume_cylinders[volume->index];

        return in_cylinder(to_shape(p, &shape->center, shape->inverse));
    }
    case 5: {
        Shape *shape = &volume_spheres[volume->index];

        return is_near(p, shape->center, length_of(shape->size[0]) + radius);
    }
    case 7: {
        vu0_q cap, end;
        Pill *pill = &volume_pills[volume->index];

        if ((u8)in_cylinder(to_shape(p, &pill->center, pill->inverse))) {
            return 1;
        }
        cap = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0x3F800000));
        end = vu0_add_xyz(vu0_turn(cap, pill->size), pill->center);
        cap = vu0_sub_xyz(p, end);
        end = vu0_mul(cap, cap);
        if ((u8)is_in_radius(end, pill)) {
            return 1;
        }
        cap = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0xBF800000, 0x3F800000));
        end = vu0_add_xyz(vu0_turn(cap, pill->size), pill->center);
        cap = vu0_sub_xyz(p, end);
        end = vu0_mul(cap, cap);
        if (is_in_radius(end, pill)) {
            return 1;
        }
        return 0;
    }
    }
    return 0;
}
