/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q position;
    u8 pad10[0x1C0];
    vu0_q f1D0;
    u8 pad1E0[0x1B0];
    vu0_q f390;
    u8 pad3A0[0xD0];
} Slot;

extern s32 D_0021DD9C;
extern Slot D_00230280[];
extern vu0_q D_002301C0;
extern u8 D_003AC8C0[];
extern vu0_q D_003AC880[];
extern vu0_q *D_00222B10;
extern u32 *D_00222B14;
extern u8 *D_00222B18;
extern void func_00453718(void *, const void *, u32);
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044DAB0(void *, s32);

static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* A vector scaled to length 1, from the sum of its squares; a zero vector stays zero. */
static __inline__ vu0_q unit_sum(vu0_q v, vu0_q sum) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize_sum(p, sum);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* The point in front of a camera, by its position and its axis. */
static __inline__ vu0_q ahead(const vu0_q *axis, const vu0_q *position, vu0_q distance) {
    return vu0_add_xyz(*position, vu0_scale_xyz(*axis, distance));
}

/* The axes of a sheet that faces along a vector, with its origin. */
static __inline__ void face(const vu0_q *origin, vu0_q way, vu0_q *m, vu0_q up) {
    vu0_q front, across, side, top, square;
    s32 acc;

    front = way;
    across = cross(up, front);
    square = vu0_mul(across, across);
    top = vu0_cross_acc(across, front, across, acc);
    side = unit_sum(across, vu0_sum_acc(square, vu0_ones(), acc));
    top = vu0_resize_at(&top, 0.75f);
    way = vu0_resize_copy(way, 0.0f);
    m[3] = vu0_set_w(vu0_add_xyz(way, *origin), vu0_w_const(0x3F80));
    m[1] = side;
    m[2] = top;
    m[0] = front;
}

/* A point turned and moved by a matrix. */
static __inline__ void transform(vu0_q *out, const vu0_q *point, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*point, m);
    *out = r[0];
}

/* Draws the sheet in front of the current camera, turned towards the player. */
void func_L01_0046D8F0(void) {
    vu0_q m[4];
    vu0_q point;
    s32 i;

    point = ahead(&D_00230280[D_0021DD9C].f390, &D_00230280[D_0021DD9C].position, vu0_const_x(0x3F800000));
    func_00453718(D_00222B18, entry(D_003AC8C0, 3), 0x20);
    face(&point, vu0_sub_xyz(D_002301C0, point), m, D_00230280[D_0021DD9C].f1D0);
    for (i = 0; i < 4; i++) {
        transform(&D_00222B10[i], &D_003AC880[i], m);
    }
    D_00222B14[0] = 0x80808080;
    D_00222B14[1] = 0x80808080;
    D_00222B14[2] = 0x80808080;
    D_00222B14[3] = 0x80808080;
    func_0044D538(&D_00222B10, 0x16);
    func_0044D2B8(&D_00222B10, 0xD, 1, 1);
    func_0044DAB0(&D_00222B10, 1);
}
