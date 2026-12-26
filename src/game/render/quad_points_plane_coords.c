/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf9 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef union {
    vu0_q q;
    f32 f[4];
} Row;

typedef struct {
    f32 x;
    f32 y;
} Uv;

/* Sets three rows to the unit matrix. */
static __inline__ void identity3(Row *m) {
    vu0_q z = vu0_rotated_axis();
    vu0_q y = vu0_rotate_lanes(z);
    vu0_q x = vu0_rotate_lanes(y);

    m[0].q = x;
    m[1].q = y;
    m[2].q = z;
}

/* Multiplies two matrices of three rows. */
static __inline__ void product3(Row *out, const Row *a, const Row *b) {
    s32 acc;

    out[0].q = vu0_turn_row(a[0].q, b[0].q, b[1].q, b[2].q, acc);
    out[1].q = vu0_turn_row(a[1].q, b[0].q, b[1].q, b[2].q, acc);
    out[2].q = vu0_turn_row(a[2].q, b[0].q, b[1].q, b[2].q, acc);
}

/* Give each of four points its two coordinates inside the triangle's plane: 0..1 along its two edges. */
void quad_points_plane_coords(const vu0_q *corner, const vu0_q *point, Uv *uv) {
    Row move[3];
    Row solve[3];
    Row full[3];
    vu0_q origin;
    vu0_q a;
    vu0_q b;
    f32 scale;
    s32 i;

    identity3(solve);
    identity3(move);
    origin = corner[0];
    a = vu0_sub_xyz(corner[1], origin);
    move[2].q = vu0_neg_xyz(origin);
    b = vu0_sub_xyz(corner[2], origin);
    scale = 1.0f / (vec_x(a) * vec_y(b) - vec_y(a) * vec_x(b));
    solve[0].f[0] = vec_y(b) * scale;
    solve[0].f[1] = -vec_y(a) * scale;
    solve[1].f[0] = -vec_x(b) * scale;
    solve[1].f[1] = vec_x(a) * scale;
    product3(full, move, solve);
    for (i = 0; i < 4; i++) {
        vu0_q at = vu0_turn_xyz(point[i], (vu0_q *)full);

        uv[i].x = vec_x(at);
        uv[i].y = vec_y(at);
    }
}
