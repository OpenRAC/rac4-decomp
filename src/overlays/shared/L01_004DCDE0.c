/* cflags: @divpad -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"

/* What the object keeps for itself. */
typedef struct {
    u8 pad0[0x110];
    vu0_q place;
} Vars;

/* An object. */
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
} Moby;

/* The frame counter. */
extern s32 D_0021DDB8;

/* The quad that is being drawn: its corners, its colours and its texture coordinates. */
extern vu0_q *D_00222B10;
extern u32 *D_00222B14;
extern s32 D_00222B18;

/* The ring that is being drawn. */
extern s32 D_00222B28;

/* The camera's three axes. */
extern vu0_q D_002301E0[];

/* The table of texture coordinates, 0x20 bytes an entry. */
extern u8 D_003AC8C0[];

/* The corners of a unit square. */
extern vu0_q D_003AC880[];

/* A random number between two limits, and a random angle. */
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);

/* Start and draw a quad. */
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D938(void *, s32, s32, s32);

/* Copies texture coordinates. */
extern void func_00453718(s32, void *, s32);

/* Draws a ring placed by a matrix. */
extern void func_L01_00555028(void *, vu0_q *, u32, s32, f32, f32, f32, s32, s32, s32);

/* An address in a table. */
static __inline__ u32 address(u32 base, u32 offset) {
    return base + offset;
}

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/* The camera's axes turned about the first one, two of them scaled, put a little in front of a point. */
static __inline__ void face(const vu0_q *position, vu0_q *out, f32 angle, f32 height, f32 width, f32 lift) {
    vu0_q quat = axis_quat(D_002301E0[0], angle * 0.5f);
    vu0_q x, y, z;
    s32 acc;

    x = vu0_spin_acc(D_002301E0[0], vu0_scale(quat, vu0_root2_x()), acc);
    y = vu0_scale_xyz(vu0_spin_acc(D_002301E0[1], vu0_scale(quat, vu0_root2_x()), acc), vu0_float_x(width));
    z = vu0_scale_xyz(vu0_spin_acc(D_002301E0[2], vu0_scale(quat, vu0_root2_x()), acc), vu0_float_x(height));
    {
        vu0_q front, r, product, ones, sum, scale;
        vu0_q saved[2];
        s32 bits, word, state;

        ones = vu0_ones();
        product = vu0_mul(x, x);
        word = vu0_word(-lift);
        sum = vu0_sum_acc(product, ones, acc);
        scale = vu0_word_x(word);
        r = x;
        vu0_rsqrt_by(scale, sum, state);
        saved[0] = sum;
        bits = vu0_low_word(sum);
        if (bits) {
            vu0_resize_product(front, r, state);
        } else {
            front = vu0_clear_xyz(x);
        }
        out[3] = vu0_set_w(vu0_add_xyz(front, *position), vu0_w_bits(0x3F800000));
    }
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

/* Stores a corner, turned and moved by a matrix. */
static __inline__ void put(vu0_q *points, s32 i, vu0_q v, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(v, m);
    points[i] = point[0];
}

/* A colour with an opacity from 0 to 1. */
static __inline__ s32 faded(s32 color, f32 a) {
    return ((s32)(a * 255.0f) << 24) | color;
}

/* FAKEMATCH: the disc saves $s1, which holds the word of the root of 2, with sq. The word is a 32-bit variable (its place in the
 * register order shows it), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L01_004DCDE0(Moby *moby) __attribute__((register_precision(s1, 128)));

/* Draws two flickering flashes at the place the object keeps, one turned by chance and one that turns with time,
 * and a turning ring around the object itself, three times its size. */
void func_L01_004DCDE0(Moby *moby) {
    vu0_q m[4];
    vu0_q place = moby->vars->place;
    s32 i;
    const vu0_q *axes;
    vu0_q three;
    f32 height, width, tall, wide;

    /* The first flash. */
    func_0044D2B8(&D_00222B10, 1, 1, 1);
    func_00453718(D_00222B18, (void *)address((u32)D_003AC8C0, 0x60), 0x20);
    D_00222B14[0] = faded(0x4080FF, func_004725D8(0.1f, 0.3f));
    D_00222B14[1] = faded(0x4080FF, func_004725D8(0.1f, 0.3f));
    D_00222B14[2] = faded(0x4080FF, func_004725D8(0.1f, 0.3f));
    D_00222B14[3] = faded(0x4080FF, func_004725D8(0.1f, 0.3f));
    height = func_004725D8(1.5f, 3.0f);
    width = func_004725D8(1.5f, 3.0f);
    face(&place, m, func_00472690(), height, width, 0.0f);
    for (i = 0; i < 4; i++) {
        put(D_00222B10, i, D_003AC880[i], m);
    }
    func_0044D538(&D_00222B10, 0x1B);
    func_0044D938(&D_00222B10, 4, 1, 1);

    /* The second flash. */
    D_00222B14[0] = 0xFF4080FF;
    D_00222B14[1] = 0xFF4080FF;
    D_00222B14[2] = 0xFF4080FF;
    D_00222B14[3] = 0xFF4080FF;
    tall = func_004725D8(1.0f, 1.2f);
    wide = func_004725D8(1.0f, 1.2f);
    face(&place, m, (f32)(D_0021DDB8 % 120 * 3) * 0.017453292f, tall, wide, 0.0f);
    for (i = 0; i < 4; i++) {
        put(D_00222B10, i, D_003AC880[i], m);
    }
    func_0044D538(&D_00222B10, 0x2A);
    func_0044D938(&D_00222B10, 4, 1, 1);

    /* The ring, along the object's own axes. */
    axes = moby->axes;
    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
    m[3] = moby->position;
    func_0044D538(&D_00222B10, 0x20);
    three = vu0_const_x(0x40400000);
    m[0] = vu0_scale_xyz(m[0], three);
    m[1] = vu0_scale_xyz(m[1], three);
    func_L01_00555028(&D_00222B28, m, 0xFF4080FF, 0, -(f32)(D_0021DDB8 % 60) / 60.0f, 0.0f, 1.0f, 8, 0, 1);
}
