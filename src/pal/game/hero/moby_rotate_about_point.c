/* cflags: -mvu0-use-vf0-vf13 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    f32 angle[4];
} Object;

extern void matrix_get_euler_angles(vu0_q *, f32 *);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Three rows from three angles. A macro, because vf15 and acc are one variable each for the whole function. */
#define EULER(m, angle) \
    { \
    f32 sc[4]; \
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy; \
    vu0_q lanes; \
 \
    lanes = vu0_c60_acc(angle[0], vf15, acc); \
    sc[0] = vec_x(lanes); \
    sc[1] = vec_x(__builtin_prot3w(lanes)); \
    sx = sc[0]; \
    cx = sc[1]; \
    lanes = vu0_c60_acc(angle[1], vf15, acc); \
    sc[0] = vec_x(lanes); \
    sc[1] = vec_x(__builtin_prot3w(lanes)); \
    sy = sc[0]; \
    cy = sc[1]; \
    lanes = vu0_c60_acc(angle[2], vf15, acc); \
    sc[0] = vec_x(lanes); \
    sc[1] = vec_x(__builtin_prot3w(lanes)); \
    sz = sc[0]; \
    cz = sc[1]; \
    sxsy = sx * sy; \
    cxsy = cx * sy; \
    m[0] = make_row(cy * cz, cy * sz, -sy); \
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx); \
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy); \
    }

/* Turns about a point: the point is where it was before, the rest moves. */
static __inline__ void turn_about(vu0_q *position, f32 *angle, vu0_q point, f32 x, f32 y, f32 z) {
    vu0_q m[4];
    vu0_q turn[4];
    vu0_q before, after;
    s32 acc;
    s32 vf15;

    EULER(m, angle)
    vu0_store_unit(&m[3]);
    {
        vu0_q out[1];

        out[0] = vu0_turn4_row(point, m[0], m[1], m[2], m[3], acc);
        before = out[0];
    }
    {
        f32 given[4];

        given[0] = x;
        given[1] = y;
        given[2] = z;
        EULER(turn, given)
        vu0_store_unit(&turn[3]);
        {
            vu0_q r0 = m[0], r1 = m[1], r2 = m[2], r3 = m[3];
            vu0_q a0 = turn[0], a1 = turn[1], a2 = turn[2], a3 = turn[3];

            m[0] = vu0_turn4_row(a0, r0, r1, r2, r3, acc);
            m[1] = vu0_turn4_row(a1, r0, r1, r2, r3, acc);
            m[2] = vu0_turn4_row(a2, r0, r1, r2, r3, acc);
            m[3] = vu0_turn4_row(a3, r0, r1, r2, r3, acc);
        }
        {
            vu0_q out[1];

            out[0] = vu0_turn4_row(point, m[0], m[1], m[2], m[3], acc);
            after = out[0];
        }
        *position = vu0_add_xyz(*position, vu0_sub_xyz(before, after));
    }
    matrix_get_euler_angles(m, angle);
}

/* Turns an object by three angles about a point fixed in the object. */
void moby_rotate_about_point(Object *object, vu0_q point, f32 x, f32 y, f32 z) {
    turn_about(&object->position, object->angle, point, x, y, z);
}
