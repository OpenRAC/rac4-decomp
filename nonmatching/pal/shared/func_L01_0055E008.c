/* cflags: @divpad -G16 -mvu0-use-vf0-vf8 */
/* PAL near miss. BYTES 166/1236 (72 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_0055E008 nonmatching/pal/shared/func_L01_0055E008.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q *corners;
    s32 *colors;
    void *image;
} Quad;

typedef struct {
    vu0_q up;
    u8 pad10[0x470 - 0x10];
} View;

extern Quad D_L00_00222350;
extern vu0_q D_L00_0022CAC0;
extern View D_L01_00230550[];
extern vu0_q D_003CFFF0[];
extern u8 D_004B1210[];
extern s32 D_0021DE24;

extern f32 func_00472F70(void);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern void func_00453F30(void *, const void *, u32);
extern void func_0044DBE0(void *, s32);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_L01_005528B0(void *, vu0_q *, s32);

/* Entry i of a table of 0x20 byte entries. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* The quaternion of a turn around an axis. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 angle) {
    s32 vf15;
    vu0_q zero = vu0_clear();
    vu0_q lanes = vu0_c60_apart(angle * 0.5f, vf15);

    return vu0_sub_y_w(vu0_scale_xyz(axis, lanes), zero, lanes);
}

/* The color word of four parts. */
static __inline__ s32 join_color(s32 alpha, s32 red, s32 green, s32 blue) {
    return (alpha << 24) | (red << 16) | ((green & 0xFF) << 8) | (blue & 0xFF);
}

/* Gives the four corners of the quad one color. */
static __inline__ void set_color(s32 color) {
    D_L00_00222350.colors[0] = color;
    D_L00_00222350.colors[1] = color;
    D_L00_00222350.colors[2] = color;
    D_L00_00222350.colors[3] = color;
}

/* Scales the second and third row of a matrix. */
static __inline__ void scale_rows(vu0_q *m, vu0_q scale) {
    m[1] = vu0_scale_xyz(m[1], scale);
    m[2] = vu0_scale_xyz(m[2], scale);
}

/* Gives a vector a length. The sum of its squares is known. */
static __inline__ vu0_q resize_by_sum(vu0_q v, vu0_q sum, f32 length) {
    vu0_q copy, out, scale;
    vu0_q saved[2];
    s32 bits, word, state;

    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("qmtc2.ni %1, %0" : "=j"(scale) : "r"(word));
    copy = v;
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(state) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(state) : "0"(copy), "h"(state));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

/* Gives a row of a matrix a length. */
static __inline__ void resize_row(vu0_q *m, s32 row, f32 length) {
    m[row] = vu0_resize_copy(m[row], length);
}

/* Draws a flickering flare at a point: three quads of falling size that face the camera, turned by a random angle. */
void func_L01_0055E008(vu0_q *at, s32 color, s32 big) {
    vu0_q m[4];
    vu0_q view, axis, side, up, quat, turned, place, sum, half;
    s32 red, green, blue, i, word, acc;
    f32 size;

    view = vu0_sub_xyz(D_L00_0022CAC0, *at);
    vu0_normalize(&view);
    axis = view;
    quat = axis_quat(axis, func_00472F70());
    side = vu0_cross_acc(view, D_L01_00230550[D_0021DE24].up, view, acc);
    turned = vu0_spin_acc(view, vu0_scale(quat, vu0_root2_x()), acc);
    view = turned;
    up = vu0_spin_acc(side, vu0_scale(quat, vu0_root2_x()), acc);
    side = up;
    up = vu0_cross_acc(up, turned, side, acc);
    place = view;
    sum = vu0_sum_acc(vu0_mul(place, place), vu0_ones(), acc);
    place = resize_by_sum(place, sum, 0.25f);
    place = vu0_add_xyz(place, *at);
    place = vu0_set_w(place, vu0_w_bits(0));
    m[0] = view;
    m[1] = side;
    m[2] = up;
    m[3] = place;
    red = color >> 17;
    green = color >> 9;
    blue = color >> 1;
    func_0044DBE0(&D_L00_00222350, 0x2C);
    func_0044D960(&D_L00_00222350, 0, 1, 1);
    half = vu0_const_x(0x3F000000);
    func_00453F30(D_L00_00222350.image, entry(D_004B1210, 3), 0x20);
    for (i = 0; i < 4; i++) {
        D_L00_00222350.corners[i] = D_003CFFF0[i];
    }
    word = join_color(func_00472E70(0x30, 0x40), red, green, blue);
    set_color(word);
    size = func_00472EB8(0.6f, 0.8f);
    if (big != 0) {
        size += size;
    }
    resize_row(m, 1, size);
    resize_row(m, 2, size);
    func_L01_005528B0(&D_L00_00222350, m, 1);
    scale_rows(m, half);
    word = color + (func_00472E70(0x40, 0x7F) << 24);
    set_color(word);
    func_L01_005528B0(&D_L00_00222350, m, 1);
    scale_rows(m, half);
    word = (func_00472E70(0x40, 0x7F) << 24) + 0x7F7F7F;
    set_color(word);
    func_L01_005528B0(&D_L00_00222350, m, 1);
}
