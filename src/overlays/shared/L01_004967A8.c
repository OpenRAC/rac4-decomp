/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q *corners;
    u32 *colors;
    void *tex;
} Square;

typedef struct {
    u8 pad0[0x1B0];
    vu0_q spots[24];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Square D_00222B10;
extern vu0_q D_002301E0[];
extern vu0_q D_003AC880[];
extern u8 D_003AC8C0[];
s32 D_00221CA0 = 0x39;
f32 D_00221CA4 = 0.5f;
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);

/* The squared length of v, which also stays in sum. */
static __inline__ f32 length_squared(const vu0_q *v, vu0_q *sum) {
    sum[0] = vu0_sum_lo_xyz(vu0_square(*v), vu0_ones());
    return vu0_read_x(sum[0]);
}

/* A vector scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* Entry i of a table of 32 bytes each. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* Sets the rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q at) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = vu0_set_w(at, vu0_w_const(0x3F80));
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 size) {
    return vu0_scale_here(v, vu0_float_x(size));
}

/* The point at, moved along a direction. */
static __inline__ vu0_q moved(const vu0_q *at, vu0_q way, f32 length) {
    return vu0_add_xyz(resized(way, length), *at);
}

/* The three rows scaled by size and placed at a point, moved towards the camera. */
static __inline__ void place_square(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, const vu0_q *at, f32 size) {
    set_rows(m, x, scaled(y, size), scaled(z, size), moved(at, x, -size));
}

/* Corner i of the square. */
static __inline__ vu0_q corner(s32 i) {
    return D_003AC880[i];
}

/* A point through a matrix. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, first, m[1], m[2], m[3], acc);
    *out = r[0];
}

/* The four corners of the square through a matrix. */
static __inline__ void set_corners(const vu0_q *m) {
    s32 i;

    for (i = 0; i < 4; i++) {
        const vu0_q *p = m;

        turn(&D_00222B10.corners[i], corner(i), p[0], p);
    }
}

/* Draws one textured square, turned to the camera, at every point of the moby's list that is not zero. */
void func_L01_004967A8(Moby *moby) {
    Vars *vars = moby->vars;
    s32 i;

    if (vars) {
        for (i = 0; i < 24; i++) {
            vu0_q sum[1];

            if (length_squared(&vars->spots[i], sum) != 0.0f) {
                vu0_q m[4];
                vu0_q *rows;

                func_0044D538(&D_00222B10, D_00221CA0);
                func_0044D2B8(&D_00222B10, 0, 1, 1);
                D_00222B10.colors[0] = 0xFF808080;
                D_00222B10.colors[1] = 0xFF808080;
                D_00222B10.colors[2] = 0xFF808080;
                D_00222B10.colors[3] = 0xFF808080;
                func_00453718(D_00222B10.tex, entry(D_003AC8C0, 3), 0x20);
                rows = m;
                place_square(rows, D_002301E0[0], D_002301E0[1], D_002301E0[2], &vars->spots[i], D_00221CA4);
                set_corners(m);
                func_0044DAB0(&D_00222B10, 1);
            }
        }
    }
}
