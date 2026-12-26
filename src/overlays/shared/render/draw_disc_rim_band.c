/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 color;
    s32 texture;
} Paint;

typedef struct {
    f32 u0, v0, u1, v1;
} Spot;

extern vu0_q camera_position[];
typedef struct {
    vu0_q *points;
    Paint *paints;
} Strip;

extern Strip quad_corners;
extern Spot *quad_uvs;
extern void matrix_make_rotation_z(vu0_q *, f32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/* The difference of two vectors, w included. */
static __inline__ vu0_q sub(vu0_q a, vu0_q b) {
    vu0_q r;

    __asm__("vsub.xyzw %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* A point moved by a matrix. */
static __inline__ vu0_q moved(vu0_q v, const vu0_q *m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m);
    return saved[0];
}

/* How far two directions of length 1 agree. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

/* Draws a band around the rim of a disc, whose colour can fade where the rim is seen from the side. */
void draw_disc_rim_band(void *unused, const vu0_q *place, s32 color, s32 texture, s32 count, s32 fade, s32 mode, f32 low, f32 start, f32 height) {
    f32 step = 1.0f / count;
    vu0_q view = unit_of(vu0_sub_xyz(camera_position[0], place[3]));
    vu0_q turn[3];
    vu0_q rim;
    vu0_q *points;
    Paint *paint;
    Spot *spot;
    vu0_q front;
    s32 i;

    matrix_make_rotation_z(turn, step * -6.2831855f);
    front = vu0_pair_const_q(0x3F800000, 0);
    rim = vu0_join(front, vu0_pair_const_q(0, 0x3F800000));
    points = quad_corners.points;
    spot = quad_uvs;
    paint = quad_corners.paints;
    for (i = 0; i <= count; i++) {
        vu0_q away;
        f32 facing;
        s32 shade;

        points[0] = moved(rim, place);
        points[1] = vu0_add_xyz(points[0], place[2]);
        away = unit_of(sub(points[0], place[3]));
        facing = fabs_asm(dot(away, vu0_from_quad(view)));
        if (fade) {
            shade = ((s32)((color >> 24) * facing) << 24) | (color & 0xFFFFFF);
        } else {
            shade = color;
        }
        paint->color = shade;
        paint->texture = texture;
        spot->u1 = spot->u0 = i * step + start;
        spot->v0 = low + 0.0f;
        spot->v1 = height + low;
        points += 2;
        paint++;
        spot++;
        rim = vu0_turn_self(rim, turn);
    }
    draw_buffers_submit(&quad_corners, (count + 1) * 2, 1, mode);
}
