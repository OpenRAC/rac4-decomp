/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

/* The colours and the texture corners of the quad that is drawn. */
typedef struct {
    s32 *colors;
    void *texcoords;
} Tables;

/* A camera: its position, then its axes. */
typedef struct {
    vu0_q rows[1];
    u8 pad10[0x470 - 0x10];
} View;

extern s32 D_0021DD9C;
extern vu0_q *D_00222B10;
extern Tables D_00222B14;
extern vu0_q D_002301C0;
extern View D_00230450[];
extern vu0_q D_003AC880[];
extern u8 D_003AC8C0[];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* v turned by a unit quaternion. */
static __inline__ vu0_q turn(vu0_q v, vu0_q quat, s32 *acc) {
    return vu0_spin_acc(v, vu0_scale_root2_apart(quat), *acc);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* Puts corner v of a sprite, turned and moved by m, at out. */
static __inline__ void place(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    *out = r[0];
}

/* The axes of a sprite that faces the camera, turned about the line of sight. */
static __inline__ void draw(const vu0_q *at, f32 size, f32 depth, f32 angle) {
    vu0_q m[4];
    vu0_q view, side, up, quat, right, top;
    s32 i, acc;

    view = vu0_sub_xyz(D_002301C0, *at);
    vu0_normalize(&view);
    quat = vu0_axis_quat(view, angle * 0.5f);
    side = vu0_cross_acc(view, D_00230450[D_0021DD9C].rows[0], view, acc);
    up = vu0_cross_acc(side, view, side, acc);
    view = vu0_spin_on_acc(view, vu0_scale_root2_apart(quat), acc);
    side = turn(side, quat, &acc);
    up = vu0_spin_acc(up, vu0_scale_root2_apart(quat), acc);
    side = vu0_resize_at_acc(&side, size, &acc);
    right = side;
    side = vu0_resize_at_acc(&up, size, &acc);
    top = side;
    up = vu0_resize_copy(view, depth);
    side = vu0_set_w_one(vu0_add_xyz(up, *at));
    set_rows(m, view, right, top, side);
    for (i = 0; i < 4; i++) {
        place(&D_00222B10[i], D_003AC880[i], m);
    }
}

/* The four corners' colour. */
static __inline__ void set_colors(s32 color) {
    D_00222B14.colors[0] = color;
    D_00222B14.colors[1] = color;
    D_00222B14.colors[2] = color;
    D_00222B14.colors[3] = color;
}

/* FAKEMATCH: the disc saves $s2, which holds the word of the root of 2, with sq. The word is a 32-bit variable (daddu copies, its place in the
 * register order), and GCC saves with sq only a register that an insn sets in a 128-bit mode: no C form gives both. */
void func_L01_00470858(void *moby, vu0_q position) __attribute__((register_precision(s2, 128)));

/* Draws a glow of three sprites at position, each half the size of the one before. */
void func_L01_00470858(void *moby, vu0_q position) {
    f32 angle, size;
    s32 color;

    size = 1.5f;
    angle = func_004725D8(0.1f, 0.3f);
    func_00472590(0x30, 0x40);
    draw(&position, size, 0.0f, angle);
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
    set_colors(0x8183F);
    func_0044D538(&D_00222B10, 0x2C);
    func_0044D2B8(&D_00222B10, 0, 2, 1);
    func_0044DAB0(&D_00222B10, 1);
    color = (func_00472590(0x40, 0x7F) << 24) | 0x803010;
    size *= 0.5f;
    draw(&position, size, 0.0f, angle);
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
    set_colors(color);
    func_0044D538(&D_00222B10, 0x2C);
    func_0044D2B8(&D_00222B10, 0, 1, 1);
    func_0044DAB0(&D_00222B10, 1);
    color = (func_00472590(0x40, 0x7F) << 24) | 0x7F7F7F;
    size *= 0.5f;
    draw(&position, size, 0.0f, angle);
    func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
    set_colors(color);
    func_0044D538(&D_00222B10, 0x2C);
    func_0044D2B8(&D_00222B10, 0, 1, 1);
    func_0044DAB0(&D_00222B10, 1);
}
