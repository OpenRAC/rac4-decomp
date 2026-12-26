/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u32 flags;
    union {
        f32 height;
        s32 joint;
        s16 joints[2];
    } u;
    s32 f8;
    f32 radius;
    vu0_q center;
} Shape;

typedef struct {
    s16 f0, f2;
    s32 count;
    s32 p8[2];
} ShapeList;

typedef struct {
    u8 p0[0x10];
    ShapeList *shapes;
} MobyClass;

typedef struct {
    vu0_q rows[4];
} Joint;

typedef struct {
    u8 p0[0x10];
    vu0_q position;
    u8 p20[4];
    MobyClass *class_;
    u8 p28[0x30];
    Joint *joints;
    u8 joint_modifiers[0x14];
    f32 scale;
    u8 p74[0x4C];
    vu0_q basis[3];
} Moby;

extern f32 rand_range(f32 low, f32 high);
extern f32 rand_angle(void);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

static __inline__ vu0_q scaled(vu0_q v, f32 scale) {
    return vu0_scale_xyz(v, vu0_float_x(scale));
}

static __inline__ void add_to(vu0_q *v, const vu0_q *other) {
    *v = vu0_add_xyz(*v, *other);
}

static __inline__ void scale_by(vu0_q *v, f32 scale) {
    *v = scaled(*v, scale);
}

static __inline__ vu0_q scaled4(vu0_q v, f32 scale) {
    return vu0_scale(v, vu0_float_x(scale));
}

static __inline__ void scale4_by(vu0_q *v, f32 scale) {
    *v = scaled4(*v, scale);
}

static __inline__ s32 inside(const vu0_q *v, f32 radius) {
    return length_of(*v) <= radius;
}

/* Sets points[i] to a random point inside a sphere of the moby's own space, in the world; center is still in 1/1024. */
static __inline__ void place_in_sphere(vu0_q *points, s32 i, vu0_q center, f32 radius, const Moby *moby) {
    for (;;) {
        f32 x = rand_range(-radius, radius);
        f32 y = rand_range(-radius, radius);
        f32 z = rand_range(-radius, radius);
        vu0_q v = vu0_join(vu0_quad_xy(x, y), vu0_z_float_q(z));

        if ((u8)inside(&v, radius)) {
            v = vu0_add_xyz(v, vu0_scale_lit(center, 1.0f / 1024.0f));
            points[i] = vu0_add_xyz(vu0_turn_self(v, moby->basis), moby->position);
            break;
        }
    }
}

/* Fills points with random places inside the volumes of a moby's class (spheres, cylinders and capsules between
   joints): density times their total volume of them, at most limit. mask selects the volumes. Returns the number.
   offset is read before it is set, as on the disc (lqc2 from 0xD0 of the frame): only its w is left.
   The spheres of the first loop get a centre that is not used there, as in the other three games. */
s32 moby_random_points_in_volumes(Moby *moby, s32 limit, vu0_q *points, u32 mask, f32 density) {
    f32 volumes[20];
    Shape *shapes[20];
    Shape *shape = (Shape *)moby->class_->shapes;
    f32 total;
    s32 count, index, last, n, i;

    if (shape == NULL) {
        return 0;
    }
    if (((ShapeList *)shape)->count <= 0) {
        return 0;
    }
    total = 0.0f;
    count = 0;
    index = 0;
    shape = (Shape *)((ShapeList *)shape + 1);
    do {
        const s16 *joints = shape->u.joints;
        u32 flags = shape->flags;
        s32 kind = flags & 0xFF;
        s32 active = flags & 0x20000;

        last = flags >> 31;
        if (!((((s32)mask >> index) ^ 1) & 1) && active) {
            shapes[count] = shape;
            switch (kind) {
            case 0:
            case 1:
            case 2: {
                vu0_q center;
                f32 radius;

                if (kind < 2) {
                    center = shape->center;
                    scale4_by(&center, moby->scale * (1.0f / 1024.0f));
                    radius = vec_w(center);
                } else {
                    vu0_q offset = shape->center;

                    center = moby->joints[shape->u.joint].rows[3];
                    add_to(&center, &offset);
                    scale_by(&center, moby->scale * (1.0f / 1024.0f));
                    radius = shape->radius * moby->scale * (1.0f / 1024.0f);
                }
                volumes[count] = radius * 4.1887903f * radius * radius;
                break;
            }
            case 3: {
                vu0_q center = shape->center;
                f32 radius, height;

                scale_by(&center, moby->scale);
                radius = vec_w(center) * moby->scale * (1.0f / 1024.0f);
                height = shape->u.height * (moby->scale * (1.0f / 1024.0f));
                volumes[count] = radius * 4.1877432f * radius * radius + radius * 1.5707964f * radius * height;
                break;
            }
            case 4: {
                vu0_q from = moby->joints[joints[0]].rows[3];
                vu0_q to = moby->joints[joints[1]].rows[3];
                f32 scale = moby->scale * (1.0f / 1024.0f);
                f32 length = length_of(vu0_sub_xyz(scaled(from, scale), scaled(to, scale)));
                f32 radius = shape->radius * moby->scale * (1.0f / 1024.0f);

                volumes[count] = radius * 1.5707964f * radius * length;
                break;
            }
            }
            total += volumes[count++];
        }
        shape++;
        index++;
    } while (!last);
    n = (s32)(density * total + 0.5f);
    if (limit < n) {
        n = limit;
    }
    for (i = 0; i < n; i++) {
        f32 value = rand_range(0.0f, total);
        Shape *volume;
        s32 kind;
        s32 j;

        for (j = 0; j < count; j++) {
            if (value < volumes[j]) {
                break;
            }
            value -= volumes[j];
        }
        volume = shapes[j];
        kind = *(u8 *)volume;
        switch (kind) {
        case 0:
        case 1:
        case 2: {
            vu0_q center;
            f32 radius;

            if (kind < 2) {
                center = scaled4(volume->center, moby->scale);
                radius = vec_w(center) * moby->scale;
            } else {
                center = scaled(vu0_add_xyz(moby->joints[volume->u.joint].rows[3], volume->center), moby->scale);
                radius = volume->radius * moby->scale;
            }
            radius *= 1.0f / 1024.0f;
            place_in_sphere(points, i, center, radius, moby);
            break;
        }
        case 3: {
            vu0_q center = scaled(volume->center, moby->scale);
            f32 height = volume->u.height * moby->scale;
            f32 radius = vec_w(center) * moby->scale;
            f32 distance, z;
            vu0_q offset;

            center = vu0_scale_lit(center, 1.0f / 1024.0f);
            height *= 1.0f / 1024.0f;
            radius *= 1.0f / 1024.0f;
            distance = sqrt_asm(rand_range(0.0f, radius * radius));
            z = rand_range(0.0f, height);
            {
                f32 pair[2];
                s32 vf15;
                vu0_q lanes = vu0_call_c60(rand_angle(), vf15);

                pair[0] = vec_x(lanes);
                pair[1] = vec_x(__builtin_prot3w(lanes));
                offset = vu0_set_xyz(offset, vu0_join(vu0_quad_floats(pair[1] * distance, pair[0] * distance), vu0_pair_const_q(0, 0)));
            }
            offset = vu0_set_z(offset, vu0_float_x(z));
            offset = vu0_add_xyz(offset, moby->position);
            points[i] = vu0_add_xyz(center, offset);
            break;
        }
        case 4: {
            vu0_q from = moby->joints[volume->u.joints[0]].rows[3];
            vu0_q along = moby->joints[volume->u.joints[1]].rows[3];
            vu0_q place;
            vu0_q length_scale = vu0_load_x(moby->scale);
            f32 radius;

            from = vu0_scale_xyz(from, length_scale);
            along = vu0_scale_xyz(along, length_scale);
            along = vu0_sub_xyz(along, from);
            place = vu0_add_xyz(scaled(along, rand_range(0.0f, 1.0f)), from);
            radius = volume->radius * moby->scale;
            radius *= 1.0f / 1024.0f;
            place_in_sphere(points, i, place, radius, moby);
            break;
        }
        }
    }
    return n;
}
