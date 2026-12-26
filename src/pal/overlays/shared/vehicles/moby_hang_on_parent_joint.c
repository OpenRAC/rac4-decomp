/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Object {
    vu0_q f0;
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q rows[3];
} Object;

extern void moby_joint_world_matrix_pal(void *, s32, vu0_q *);

/* The unit vector along a x b. */
static __inline__ void unit_cross(vu0_q *out, const vu0_q *a, const vu0_q *b)
{
    vu0_q r = vu0_cross_xyz(*b, *a, *b);

    vu0_normalize(&r);
    *out = r;
}

/* Make the first row perpendicular to the others. */
static __inline__ void first_row(Object *object)
{
    vu0_q *m = object->rows;
    vu0_q a = m[1], b = m[2];
    vu0_q r = vu0_cross_xyz(b, a, b);

    vu0_normalize(&r);
    m[0] = r;
}

/* The direction of an angle on the ground plane. */
static __inline__ vu0_q direction(f32 angle)
{
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1], pair[0]), vu0_pair_const_q(0, 0));
}

/* Turn a row on the ground plane. */
static __inline__ void aim(vu0_q *row, f32 angle)
{
    *row = vu0_set_xyz(*row, direction(angle));
}

/* Place the object on the other one's root, turned by the angle. */
void moby_hang_on_parent_joint(Object *object, void *parent, f32 angle)
{
    vu0_q matrix[4];
    vu0_q *rows;

    moby_joint_world_matrix_pal(parent, 0, matrix);
    rows = object->rows;
    rows[2] = matrix[2];
    object->position = matrix[3];
    aim(&object->rows[0], angle);

    unit_cross(&object->rows[1], &object->rows[2], &object->rows[0]);
    first_row(object);
}
