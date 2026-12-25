/* cflags: -G16 @divpad -mvu0-use-vf0-vf12 */
/* PAL counterpart of func_L01_003D49F8. */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

/* A skeleton: the rows of its turn and its kind. */
typedef struct {
    u8 pad0[0xBC];
    s16 kind;
    u8 padBE[2];
    vu0_q turn[3];
} Frame;

/* The object's variables. */
typedef struct {
    u8 pad0[0x50];
    vu0_q position;
} Vars;

/* An object. */
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 pad1C[4];
    u8 state;
    u8 pad21[0x49];
    u16 count;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[8];
    Frame *frame;
} Moby;

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear_here(), lanes);
}

/* A quad for the drawing code. */
typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    u8 pad70[8];
    u64 texture;
    u64 pad80;
    u64 alpha;
} Quad;

/* The square being drawn: its corners, their colours and its texture. */
typedef struct {
    vu0_q *corners;
    u32 *colors;
    s32 tex;
} Square;

s32 D_00220D28__pal = 0x15;
extern vu0_q D_003A0CC0[];
extern vu0_q D_003A0DC0[];
vu0_q *D_00220CFC = D_003A0CC0;
vu0_q *D_00220D00__pal = D_003A0DC0;
f32 D_00220D2C = 2.0f;
extern s16 D_L01_003A0EC0[4][4];
extern vu0_q D_L01_002302C0[];
extern u64 func_004495D8(s32, s32);
extern void func_0044E200(void *, Quad *, s32, s32);
extern void func_0044E528(void *, s32, u64, s32);
extern f32 func_00454448(f32, f32);
extern s32 func_L01_003D3EA0(Moby *);
extern s32 func_00475F88(s32, s32, f32);
extern Square D_L01_00222C10;
extern s32 D_0021DE40;
extern vu0_q D_L01_002302E0[];
extern u8 D_L01_003AC8C0[];
extern vu0_q D_L01_003AC880[];
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044E158(void *, s32);
extern void func_00453F30(s32, void *, s32);

/* The object is in one of its last two states. */
static __inline__ s32 is_ending(const Moby *moby) {
    return moby->state == 3 || moby->state == 4;
}

/* An entry of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Writes a point, turned and moved by a matrix, into a list. */
static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* A point turned and moved by a matrix. */
static __inline__ vu0_q placed(vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    return point[0];
}

/* Copies a vector. */
static __inline__ void set(vu0_q *o, const vu0_q *v) {
    *o = *v;
}

/* Takes a vector from another one. */
static __inline__ void take(vu0_q *v, const vu0_q *other) {
    *v = vu0_sub_xyz(*v, *other);
}

/* The turn of a frame as a matrix with nothing in its last row but the 1. */
static __inline__ void set_matrix(vu0_q *m, const vu0_q *turn) {
    m[0] = turn[0];
    m[1] = turn[1];
    m[2] = turn[2];
    vu0_store_unit(&m[3]);
}

/* Gives a vector another height. */
static __inline__ void raise(vu0_q *v, const f32 *y) {
    *v = vu0_set_y(*v, vu0_float_x(*y));
}

/* Makes a vector longer. */
static __inline__ void grow(vu0_q *v, f32 scale) {
    *v = vu0_scale_xyz(*v, vu0_float_x(scale));
}

/* The camera's axes turned about the first one, scaled, and put a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 size, f32 distance, f32 angle) {
    vu0_q quat = axis_quat(D_L01_002302E0[0], angle);
    vu0_q x, y, z;
    s32 acc;

    x = vu0_spin_acc(D_L01_002302E0[0], vu0_scale(quat, vu0_root2_x()), acc);
    y = vu0_spin_acc(D_L01_002302E0[1], vu0_scale(quat, vu0_root2_x()), acc);
    z = vu0_spin_acc(D_L01_002302E0[2], vu0_scale(quat, vu0_root2_x()), acc);
    grow(&y, size);
    grow(&z, size);
    {
        vu0_q in = x, front, r, product, ones, sum, scale;
        vu0_q saved[2];
        s32 bits, word, state;

        ones = vu0_ones();
        product = vu0_mul(in, in);
        word = vu0_word(-distance);
        sum = vu0_sum_acc(product, ones, acc);
        scale = vu0_word_x(word);
        r = in;
        vu0_rsqrt_by(scale, sum, state);
        saved[0] = sum;
        bits = vu0_low_word(sum);
        if (bits) {
            vu0_resize_product(front, r, state);
        } else {
            front = vu0_clear_xyz(in);
        }
        out[3] = vu0_set_w(vu0_add_xyz(front, *position), vu0_w_bits(0x3F800000));
    }
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

/* Draws a square at a point, turned to the camera. */
static __inline__ void draw_square(const vu0_q *position, f32 size, f32 distance, f32 angle) {
    vu0_q m[4];
    s32 i;

    face(position, m, size, distance, angle * 0.5f);
    for (i = 0; i < 4; i++) {
        put(D_L01_00222C10.corners, i, D_L01_003AC880[i], m);
    }
    func_0044E158(&D_L01_00222C10, 1);
}

/* Sets the colour of the square's four corners. */
static __inline__ void set_color(u32 color) {
    D_L01_00222C10.colors[0] = color;
    D_L01_00222C10.colors[1] = color;
    D_L01_00222C10.colors[2] = color;
    D_L01_00222C10.colors[3] = color;
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L01_003D4D78(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Draws the object's two glows, which turn against each other, and, while the test of its state holds, the four quads that bend the picture behind it. The
 * do { } while (0) keeps the colour, the height and the frame's kind in one block, as the disc has them. */
void func_L01_003D4D78(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars == 0) {
        return;
    }
    if (!is_ending(moby) || moby->count < 8) {
        s32 alpha = 0x40;
        f32 size;
        u32 color;

        if (is_ending(moby)) {
            alpha = func_00475F88(0x40, 0, (f32)moby->count / 8.666667f);
        }
        color = (alpha << 24) | 0x404080;
        size = 0.4f;
        if (is_ending(moby)) {
            size += (f32)moby->count / 17.0f;
        }
        func_0044DBE0(&D_L01_00222C10, 0x59);
        func_0044D960(&D_L01_00222C10, 0, 1, 1);
        set_color(color);
        func_00453F30(D_L01_00222C10.tex, entry(D_L01_003AC8C0, 3), 0x20);
        draw_square(&vars->position, size, 0.0f, (f32)(D_0021DE40 % 60) * 3.14159274f / 30.0f - 3.14159274f);
        func_00453F30(D_L01_00222C10.tex, entry(D_L01_003AC8C0, 0), 0x20);
        draw_square(&vars->position, size, 0.0f, -((f32)(D_0021DE40 % 70) * 3.14159274f / 35.0f) - 3.14159274f);
    }
    if (func_L01_003D3EA0(moby)) {
        Quad quad;
        vu0_q m[4];
        const vu0_q *points;
        s32 i, j, n;
        f32 z;
        s32 kind;
        const Frame *frame;
        register u32 color __asm__("$3"); /* FAKEMATCH: a pin; the disc leaves the free $v0 out, which local-alloc does only beside a value that still lives in it: no plain form keeps the texture that long. */
        register u64 alpha __asm__("$4"); /* FAKEMATCH: a pin, for the same reason as color. */

        for (n = 3; n != -1; n--) {
        }
        quad.texture = func_004495D8(D_00220D28__pal, 1);
        alpha = 0x8000000044UL;
        quad.alpha = alpha;
        do {
            color = 0x107F7F7F;
            quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = color;
            z = moby->z;
            kind = 0x1F5;
        } while (0);
        frame = moby->frame;
        set_matrix(m, frame->turn);
        ((f32 *)&m[3])[2] = z;
        points = frame->kind == kind ? D_00220D00__pal : D_00220CFC;
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 4; i++) {
                vu0_q away;

                {
                    vu0_q corner = placed(points[D_L01_003A0EC0[j][i]], m), eye;

                    set(&quad.v[i], &corner);
                    eye = D_L01_002302C0[0];
                    away = corner;
                    take(&away, &eye);
                }
                {
                    f32 y = vec_z(away);

                    raise(&away, &y);
                }
                away = vu0_resize_xy(&away, D_00220D2C);
                quad.uv[i][0] = vec_x(away) * 0.5f + 0.5f;
                quad.uv[i][0] = func_00454448(quad.uv[i][0], 8.0f);
                quad.uv[i][1] = vec_y(away) * 0.5f + 0.5f;
                quad.uv[i][1] = func_00454448(quad.uv[i][1], 8.0f);
            }
            func_0044E200(&D_L01_00222C10, &quad, 0, 0);
        }
        func_0044E528(&D_L01_00222C10, 0x47, 0x5360B, 0);
    }
}
