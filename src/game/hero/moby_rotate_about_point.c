/* cflags: @divpad -mvu0-use-vf0-vf13 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    f32 angle[4];
} Part;

extern void matrix_get_euler_angles(vu0_q *, f32 *);

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rows of three angles. */
#define EULER_ROWS(m, angle, vf15, acc)                                        \
    {                                                                          \
        f32 sc[4];                                                             \
        f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;                                \
        vu0_q lanes;                                                           \
                                                                               \
        lanes = vu0_c60_acc((angle)[0], vf15, acc);                            \
        sc[0] = vec_x(lanes);                                                  \
        sc[1] = vec_x(__builtin_prot3w(lanes));                                \
        sx = sc[0];                                                            \
        cx = sc[1];                                                            \
        lanes = vu0_c60_acc((angle)[1], vf15, acc);                            \
        sc[0] = vec_x(lanes);                                                  \
        sc[1] = vec_x(__builtin_prot3w(lanes));                                \
        sy = sc[0];                                                            \
        cy = sc[1];                                                            \
        lanes = vu0_c60_acc((angle)[2], vf15, acc);                            \
        sc[0] = vec_x(lanes);                                                  \
        sc[1] = vec_x(__builtin_prot3w(lanes));                                \
        sz = sc[0];                                                            \
        cz = sc[1];                                                            \
        sxsy = sx * sy;                                                        \
        cxsy = cx * sy;                                                        \
        (m)[0] = make_row(cy * cz, cy * sz, -sy);                              \
        (m)[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);  \
        (m)[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy); \
    }

/* out = v times the matrix m, by way of the stack. */
#define TURN_POINT(out, v, m, acc)           \
    {                                        \
        vu0_q turned[1];                     \
                                             \
        turned[0] = vu0_turn4_row(v, (m)[0], (m)[1], (m)[2], (m)[3], acc);    \
        out = turned[0];                     \
    }

/* out = a times m; out may be m. */
#define TURN_ROWS(out, a, m, acc)          \
    {                                      \
        vu0_q x_row, y_row, z_row, w_row;  \
                                           \
        x_row = vu0_turn4_row((a)[0], (m)[0], (m)[1], (m)[2], (m)[3], acc); \
        y_row = vu0_turn4_row((a)[1], (m)[0], (m)[1], (m)[2], (m)[3], acc); \
        z_row = vu0_turn4_row((a)[2], (m)[0], (m)[1], (m)[2], (m)[3], acc); \
        w_row = vu0_turn4_row((a)[3], (m)[0], (m)[1], (m)[2], (m)[3], acc); \
        (out)[0] = x_row;                  \
        (out)[1] = y_row;                  \
        (out)[2] = z_row;                  \
        (out)[3] = w_row;                  \
    }

/* Turns a part by three angles about a point of its own that stays where it is. */
void moby_rotate_about_point(Part *part, vu0_q offset, f32 x, f32 y, f32 z) {
    vu0_q m[4], r[4];
    vu0_q before, after;
    s32 acc, vf15;
    u32 angle_at;
    const f32 *angle;

    angle_at = (u32)part->angle;
    angle = (const f32 *)angle_at;
    EULER_ROWS(m, angle, vf15, acc);
    vu0_store_unit(&m[3]);
    TURN_POINT(before, offset, m, acc);
    {
        f32 turn[4];

        turn[0] = x;
        turn[1] = y;
        turn[2] = z;
        EULER_ROWS(r, turn, vf15, acc);
        vu0_store_unit(&r[3]);
        TURN_ROWS(m, r, m, acc);
        TURN_POINT(after, offset, m, acc);
    }
    part->position = vu0_add_xyz(part->position, vu0_sub_xyz(before, after));
    matrix_get_euler_angles(m, part->angle);
}
