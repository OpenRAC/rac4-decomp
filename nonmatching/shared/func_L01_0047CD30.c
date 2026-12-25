/* Not matching yet: BYTES 329/1452 (92 words differ) (tools/try_func.py func_L01_0047CD30 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

/* A record that names its player. */
typedef struct {
    u8 pad0000[0x26E4];
    s32 player;
} Owner;

/* What the object keeps for itself: the timer goes from 0 to 7. */
typedef struct {
    u8 pad00[0x24];
    f32 angle;
    u8 pad28[0x2C - 0x28];
    u8 active;
    u8 timer;
    u8 pad2E[0x34 - 0x2E];
    Owner *owner;
} Vars;

/* An object. */
typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

/* The axes of a camera. */
typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

/* The direction the sheets face. */
extern vu0_q D_00221A00[];
vu0_q *D_00221A10 = D_00221A00;

/* The camera's place, the axes of every camera and the camera in use. */
extern vu0_q D_002301C0[];
extern Axes D_00230450[];
extern s32 D_0021DD9C;

/* Flags of what was drawn. */
extern struct { s32 n; } D_00220438;

/* The quad that is being drawn: its corners, then their colours and texture coordinates. */
extern vu0_q *D_00222B10;
extern struct {
    s32 *colors;
    void *texcoords;
} D_00222B14;

/* The corners of a unit square. */
extern vu0_q D_003AC880[4];

/* The table of texture coordinates, 0x20 bytes an entry. */
extern u8 D_003AC8C0[];

/* Sets the blend mode of a quad. */
extern void func_0044D2B8(void *, s32, s32, s32);

/* Sets the texture of a quad. */
extern void func_0044D538(void *, s32);

/* Draws a quad. */
extern void func_0044DAB0(void *, s32);

/* Copies bytes. */
extern void func_00453718(void *, const void *, u32);

/* A number that a player has for a kind of thing. */
extern s32 func_00547D58(s32, s32);

/* Two pairs of words as a quadword. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

#define c60(angle, vf15)                                           \
    __extension__({                                                          \
        vu0_q lanes_;                                                        \
        __asm__("qmtc2.ni %1, $vf15" : "=h"(vf15) : "r"(angle) : "vf15");    \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15"                         \
                : "=r"(lanes_) : "h"(vf15) : "vf15", "lo");            \
        lanes_;                                                              \
    })

static __inline__ vu0_q ra(const vu0_q *v, f32 length, s32 *acc) {
    vu0_q weight = vu0_ones();
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, q, word;

    r = *v;
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(length));
    out = r;
    sum = vu0_sum_acc(vu0_square(out), weight, *acc);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

static __inline__ vu0_q rb(const vu0_q *v, f32 length, s32 *acc) {
    vu0_q weight = vu0_ones();
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, q, word;

    r = *v;
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    out = r;
    sum = vu0_sum_acc(vu0_square(out), weight, *acc);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

static __inline__ vu0_q rc(const vu0_q *v, f32 length, s32 *acc) {
    vu0_q weight = vu0_ones();
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, q, word;

    r = *v;
    scale = vu0_float_x(length);
    out = r;
    sum = vu0_sum_acc(vu0_square(out), weight, *acc);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

static __inline__ vu0_q rd(const vu0_q *v, f32 length, s32 *acc) {
    vu0_q weight = vu0_ones();
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, q, word;

    r = *v;
    scale = vu0_from_float(length);
    out = r;
    sum = vu0_sum_acc(vu0_square(out), weight, *acc);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

static __inline__ vu0_q re(const vu0_q *v, f32 length, s32 *acc) {
    vu0_q weight = vu0_ones();
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, q, word;

    r = *v;
    scale = vu0_move_x(length);
    out = r;
    sum = vu0_sum_acc(vu0_square(out), weight, *acc);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

static __inline__ vu0_q rf(const vu0_q *v, f32 length, s32 *acc) {
    vu0_q weight = vu0_ones();
    vu0_q out, r, sum, scale;
    vu0_q saved[2];
    s32 bits, q, word;

    r = *v;
    word = vu0_word(length);
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    out = r;
    sum = vu0_sum_acc(vu0_square(out), weight, *acc);
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "+j"(out));
    }
    return out;
}

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* Three axes with the first along a direction; the second is square to it and to another one. */
static __inline__ void axes_from(vu0_q *axes, vu0_q front, vu0_q up) {
    s32 acc;

    axes[0] = front;
    axes[1] = vu0_cross_acc(front, up, front, acc);
    axes[2] = vu0_cross_acc(axes[1], front, axes[1], acc);
}

/* The first three rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
}

/* A corner of the sheet, turned and moved by a matrix. */
static __inline__ void put_corner(vu0_q *out, s32 i, vu0_q *point, const vu0_q *matrix) {
    *point = vu0_turn4(D_003AC880[i], matrix);
    out[i] = *point;
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
}

/* v turned by a unit quaternion. */
#define TURN(v, quat, acc) \
    vu0_spin_acc(v, vu0_scale(quat, vu0_root2_q()), acc)

/* Draws the quad whose corners are set. */
static __inline__ void finish(s32 color) {
    set_colors(color);
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
    func_0044D2B8(&D_00222B10, 1, 1, 1);
    func_0044D538(&D_00222B10, 0x29);
    func_0044DAB0(&D_00222B10, 1);
}

/* Makes the matrix of a square sheet that faces a direction, turned about it by an angle. */
static __inline__ void turn_sheet(vu0_q *up, vu0_q *matrix, const vu0_q *place, const vu0_q *normal, f32 size, f32 angle) {
    s32 vf15;
    vu0_q lanes, front, quat, scale, side, x, y, z;
    s32 acc;

    up[0] = vu0_rotated_axis();
    front = *normal;
    quat = vu0_axis_quat(front, angle * 0.5f);
    if (fabs_asm(vec_z(front)) < 0.9f) {
        axes_from(matrix, front, up[0]);
    } else {
        axes_from(matrix, front, join(vu0_xy_const(0xBF800000, 0), vu0_z_const(0)));
    }
    side = matrix[1];
    scale = vu0_float_x(size);
    matrix[1] = vu0_scale_xyz(side, scale);
    matrix[2] = vu0_scale_xyz(matrix[2], scale);
    x = matrix[0];
    x = TURN(x, quat, acc);
    y = matrix[1];
    y = TURN(y, quat, acc);
    z = matrix[2];
    z = TURN(z, quat, acc);
    matrix[3] = vu0_set_w(*place, vu0_w_const(0x3F80));
    set_rows(matrix, x, y, z);
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* The four rows of a matrix. */
static __inline__ void set_rows4(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* A vector scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length, s32 *acc) {
    return vu0_resize_at_acc(&v, length, acc);
}

static __inline__ void face_axes(vu0_q front, vu0_q row, vu0_q *view, vu0_q *side, vu0_q *up) {
    s32 acc;

    *view = front;
    *side = vu0_cross_acc(front, row, front, acc);
    *up = vu0_cross_acc(*side, front, *side, acc);
}
static __inline__ void face_axes2(vu0_q front, vu0_q row, vu0_q *view, vu0_q *side, vu0_q *up) {
    s32 acc;

    *view = front;
    *side = vu0_cross_acc(*view, row, *view, acc);
    *up = vu0_cross_acc(*side, *view, *side, acc);
}
static __inline__ void face_axes3(vu0_q front, const vu0_q *row, vu0_q *view, vu0_q *side, vu0_q *up) {
    s32 acc;

    *view = front;
    *side = vu0_cross_acc(*view, *row, *view, acc);
    *up = vu0_cross_acc(*side, *view, *side, acc);
}

/* Makes the matrix of a square sheet that faces the camera. */
static __inline__ void face(vu0_q *m, const vu0_q *place, f32 size) {
    vu0_q view, eye, side, up, right, high, base, row, tall;
    const Axes *axes;
    s32 acc;

    eye = vu0_sub_xyz(D_002301C0[0], *place);
    row = D_00230450[D_0021DD9C].rows[0];
    view = eye;
    side = cross(view, row, view, &acc);
    up = cross(side, view, side, &acc);
    right = ra(&side, size, &acc);
    high = rb(&up, size, &acc);
    vu0_resize_into(base, eye, 0.0f);
    eye = vu0_add_xyz(base, *place);
    base = eye;
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows4(m, view, right, high, base);
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

static __inline__ void put_row(vu0_q *out, const vu0_q *v, const vu0_q *m, vu0_q x) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(*v, x, m[1], m[2], m[3], acc);
    *out = r[0];
}

/* Draws two growing sheets at a place: one turned about the vertical, one that faces the camera. */
void func_L01_0047CD30(Moby *moby, vu0_q place) {
    Vars *vars = moby->vars;
    vu0_q up[1];
    vu0_q turned[4];
    vu0_q matrix[4];
    vu0_q *rows;
    s32 i, j;

    if (vars->active) {
        f32 time = (f32)vars->timer / 7.0f;

        if (time != 0.0f) {
            s32 color = 0xFF001FFF;

            if (func_00547D58(vars->owner->player, 0xA) >= 9) {
                color = 0xFFFF1F00;
            }
            D_00220438.n |= 1;
            turn_sheet(up, turned, &place, D_00221A10, time * 5.0f, vars->angle);
            for (i = 0; i < 4; i++) {
                put_corner(D_00222B10, i, up, turned);
            }
            finish(color);
            D_00220438.n |= 1;
            rows = matrix;
            face(rows, &place, time * 1.7f);
            for (j = 0; j < 4; j++) {
                const vu0_q *m = matrix;

                put_at(&D_00222B10[j], &D_003AC880[j], m);
            }
            finish(color);
        }
    }
}
