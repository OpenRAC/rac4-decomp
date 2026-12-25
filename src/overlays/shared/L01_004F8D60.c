/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x4E];
    u8 f4E;
    u8 pad4F[0x60 - 0x4F];
    u32 colors[4];
    u8 pad70[0xD0 - 0x70];
    u8 trail[0x10];
    vu0_q place;
    u8 padF0[0x30];
    vu0_q end;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0x34 - 0x21];
    u16 f34;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x40];
    f32 sizes[2][2];
} Look;

typedef struct {
    vu0_q f0;
    u8 pad10[0x460];
} Slot;

extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);
extern s32 func_L01_0055AAA8(void *, vu0_q, vu0_q, f32, f32);
extern void func_00451938(void *, void *, s32, void *, f32);
extern s32 D_0021DD9C;
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    f32 (*texcoords)[2];
} D_00222B14;
extern s32 D_00222B28;
extern vu0_q D_002301C0;
extern Slot D_00230450[];
extern Look D_003ABB10;
extern vu0_q D_003AC880[];
extern u8 D_003AC8C0[];

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/* A point turned and moved by a matrix. */
static __inline__ void transform(vu0_q *out, const vu0_q *point, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*point, m);
    *out = r[0];
}

/* A vector scaled to a length, taken by value; a zero vector stays zero. */
static __inline__ vu0_q resize_value(vu0_q v, f32 length, s32 *acc) {
    vu0_q out, r, product, weight, sum, scale, saved[2];
    s32 word, state;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    word = vu0_word(length);
    sum = vu0_sum_acc(product, weight, *acc);
    scale = vu0_word_x(word);
    r = v;
    vu0_rsqrt_by(scale, sum, state);
    saved[0] = sum;
    if (vu0_low_word(sum)) {
        vu0_resize_product(out, r, state);
    } else {
        out = vu0_clear_xyz(v);
    }
    return out;
}

/* Turns a vector by the quaternion of half a turn. */
static __inline__ void turn_by(vu0_q *v, const vu0_q *quat, s32 *acc) {
    *v = vu0_spin_acc(*v, vu0_scale(*quat, vu0_root2_x()), *acc);
}

/* The same for the first turn, right behind the cross products. */
static __inline__ void turn_first(vu0_q *v, const vu0_q *quat, s32 *acc) {
    *v = vu0_spin_on_acc(*v, vu0_scale(*quat, vu0_root2_x()), *acc);
}

/* Draws a square at a point, turned to the camera and by a random angle. */
static __inline__ void draw_square(const vu0_q *position, f32 size, f32 angle) {
    vu0_q m[4];
    f32 distance = size * 0.5f;
    s32 i;
    vu0_q way, across, top, quat, side, high;
    s32 acc;

    way = vu0_sub_xyz(D_002301C0, *position);
    vu0_normalize(&way);
    quat = axis_quat(way, angle * 0.5f);
    across = vu0_cross_acc(way, D_00230450[D_0021DD9C].f0, way, acc); top = vu0_cross_acc(across, way, across, acc);
    turn_first(&way, &quat, &acc);
    turn_by(&across, &quat, &acc);
    turn_by(&top, &quat, &acc);
    side = across = resize_value(across, size, &acc);
    top = vu0_resize_at_acc(&top, size, &acc);
    high = top;
    top = vu0_resize_at_acc(&way, distance, &acc);
    across = vu0_add_xyz(top, *position);
    m[3] = vu0_set_w(across, vu0_unit_r());
    m[1] = side;
    m[2] = high;
    m[0] = way;
    for (i = 0; i < 4; i++) {
        transform(&D_00222B10[i], &D_003AC880[i], m);
    }
    func_0044DAB0(&D_00222B10, 1);
}

/* Gives the four corners one colour. */
static __inline__ void set_colors(u32 color) {
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
}

/* FAKEMATCH: the disc saves $s0, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L01_004F8D60(Moby *moby) __attribute__((register_precision(s0, 128)));

/* Draws a shot: its trail once it moves, and at five of its states two flickering squares of light in its own colours. */
void func_L01_004F8D60(Moby *moby) {
    Vars *vars = moby->vars;
    f32 size;

    if (vars == 0 || moby == 0 || moby->f20 == 0xFE || moby->f20 == 0xFD || (moby->f34 & 2)) {
        return;
    }
    if (func_L01_0055AAA8(&D_00222B28, vars->place, vars->end, 128.0f, 5.0f) == -1) {
        return;
    }
    if (vars->f4E == 0) {
        func_00451938(&D_00222B28, vars->trail, 2, &D_003ABB10, 1.0f);
    }
    if (moby->f20 == 1 || moby->f20 == 3 || moby->f20 == 4 || moby->f20 == 6 || moby->f20 == 10) {
        func_0044D538(&D_00222B10, 0x31);
        func_0044D2B8(&D_00222B10, 0, 1, 1);
        func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
        set_colors(vars->colors[0]);
        size = func_004725D8(D_003ABB10.sizes[0][0], D_003ABB10.sizes[0][1]);
        size += size;
        draw_square(&vars->place, size, func_00472690());
        set_colors(vars->colors[2]);
        size *= func_004725D8(D_003ABB10.sizes[1][0], D_003ABB10.sizes[1][1]);
        draw_square(&vars->place, size, func_00472690());
    }
}
