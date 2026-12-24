/* cflags: @divpad -mvu0-use-vf0-vf8 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} TexCoord;

/* One player's camera axes; the entries are 0x470 bytes apart. */
typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

/* The camera's position. */
extern vu0_q D_002301C0;
extern Axes D_00230450[];
extern s32 D_0021DD9C;

/* The quad that is being drawn: its corners, then their colours and texture coordinates. */
extern vu0_q *D_00222B10;
extern struct {
    s32 *colors;
    TexCoord *texcoords;
} D_00222B14;

/* The corners of a unit square. */
extern const union {
    vu0_q point;
    f32 f[4];
} D_003AC880[4];

/* The table of texture coordinates, 0x20 bytes an entry. */
extern u8 D_003AC8C0[];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_004963C8(void *, void *, s32);

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* A corner of the sheet, turned and moved by a matrix. */
static __inline__ void put_corner(vu0_q *out, s32 i, const vu0_q *matrix) {
    vu0_q point[1];

    point[0] = vu0_turn4(D_003AC880[i].point, matrix);
    out[i] = point[0];
}

/* The matrix of a square that faces along a direction, moved along it by a distance. */
static __inline__ void face(vu0_q *m, vu0_q way, const vu0_q *up, const vu0_q *place, f32 size, f32 nearer) {
    vu0_q front = way;
    vu0_q side, top;
    s32 acc;

    side = vu0_cross_acc(front, *up, front, acc);
    top = vu0_cross_acc(side, front, side, acc);
    side = vu0_resize_at_acc2(&side, size, &acc);
    top = vu0_resize_at_acc2(&top, size, &acc);
    way = vu0_resize_at_acc2(&way, nearer, &acc);
    set_rows(m, front, side, top, vu0_set_w(vu0_add_xyz(way, *place), vu0_w_const(0x3F80)));
}

/* The corners of a square that faces the camera, moved towards it by a distance. */
static __inline__ void put_corners(const vu0_q *place, f32 size, f32 nearer) {
    vu0_q matrix[4];
    vu0_q way = vu0_sub_xyz(D_002301C0, *place);
    s32 i;

    face(matrix, way, &D_00230450[D_0021DD9C].rows[0], place, size, nearer);
    for (i = 0; i < 4; i++) {
        put_corner(D_00222B10, i, matrix);
    }
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
}

/* How far two points are apart. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(way, way), vu0_ones()), saved));
}

/* Draws a square that faces the camera: once with the glow's texture, then with given texture coordinates, or else with
 * what stands behind it on the screen, spread by an amount that falls with the distance. */
void func_L01_0055CC10(const vu0_q *place, s32 alpha, f32 size, f32 spread, f32 nearer, TexCoord **coords) {
    s32 i;

    put_corners(place, size, nearer);
    set_colors(alpha << 24 | 0x808080);
    func_0044D538(&D_00222B10, 0x3B);
    func_0044D2B8(&D_00222B10, 8, 1, 1);
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
    func_0044DAB0(&D_00222B10, 1);
    func_0044D538(&D_00222B10, -1);
    func_0044D2B8(&D_00222B10, 10, 2, 1);
    if (coords != 0) {
        for (i = 0; i < 4; i++) {
            D_00222B14.texcoords[i].u = coords[i]->u;
            D_00222B14.texcoords[i].v = coords[i]->v;
        }
    } else {
        spread *= 1.0f / (distance(*place, D_002301C0) + 1.0f);
        spread = spread > 0.03f ? 0.03f : spread;
        spread = spread < -0.03f ? -0.03f : spread;
        func_004963C8(D_00222B10, D_00222B14.texcoords, 4);
        for (i = 0; i < 4; i++) {
            f32 across = D_003AC880[i].f[1] * spread;
            f32 down = D_003AC880[i].f[2] * spread;

            D_00222B14.texcoords[i].u += across;
            D_00222B14.texcoords[i].v += down;
        }
    }
    func_0044DAB0(&D_00222B10, 1);
}
