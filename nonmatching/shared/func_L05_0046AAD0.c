/* Not matching yet: SIZE ours 1168 / disc 1172 (tools/try_func.py func_L05_0046AAD0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x30C];
    s32 team;
} Owner;

typedef struct {
    u8 pad00[0x170];
    Owner *owner;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    s32 color;
    u8 pad4[0xC];
} Team;

typedef struct {
    vu0_q position;
    u8 pad10[0x470 - 0x10];
} View;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

vu0_q *D_00221840 = 0;
extern vu0_q *D_00222910;
extern s32 *D_00222914;
extern void *D_00222918;
extern s32 D_0021DD9C;
extern View D_0022D100[];
extern Axes D_0022D390[];
extern vu0_q D_003A7710[4];
extern u8 D_003A7750[];
extern Team D_003B7D60[];

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0046C880(Moby *, s32, vu0_q *);
extern f32 func_00472690(void);

#define ROOT(q) __extension__({ vu0_q x_, q_ = (q), r_; s32 h_; __asm__("lui %0, 0x3FB5" : "=r"(h_)); __asm__("ori %0, %0, 0x4F3" : "+r"(h_)); __asm__("qmtc2 %1, %0" : "=j"(x_) : "r"(h_)); __asm__("vmulx.xyzw %0, %1, %2x" : "=j"(r_) : "j"(q_), "j"(x_)); r_; })
static __inline__ const vu0_q *eye_row(s32 i) {
    s32 at = i * 0x470;
    return (const vu0_q *)((const u8 *)D_0022D390 + at);
}
/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* v with w = 1. */
static __inline__ vu0_q set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* v turned by a unit quaternion. */
static __inline__ vu0_q turn(vu0_q v, vu0_q quat, s32 *acc) {
    return vu0_spin_acc(v, ROOT(quat), *acc);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* The place of one of the object's parts. */
static __inline__ void part_place(vu0_q *out, Moby *moby, s32 part) {
    vu0_q m[4];
    vu0_q r[1];

    func_0046C880(moby, part, m);
    r[0] = vu0_turn4(*D_00221840, m);
    *out = r[0];
}

/* Puts the four corners of a sprite, turned about the line of sight. */
static __inline__ void place_turned(const vu0_q *at, f32 size, f32 depth, f32 angle) {
    vu0_q m[4];
    vu0_q view, side, up, quat, right;
    const vu0_q *p;
    s32 i, acc;

    view = vu0_sub_xyz(D_0022D100[0].position, *at);
    vu0_normalize(&view);
    side = cross(view, *eye_row(D_0021DD9C), view, &acc);
    up = cross(side, view, side, &acc);
    quat = vu0_axis_quat(view, angle * 0.5f);
    view = turn(view, quat, &acc);
    side = turn(side, quat, &acc);
    up = turn(up, quat, &acc);
    side = vu0_resize_at_acc(&side, size, &acc);
    right = side;
    side = vu0_resize_at_acc(&up, size, &acc);
    up = side;
    side = vu0_resize_at_acc(&view, depth, &acc);
    side = set_w1(vu0_add_xyz(side, *at));
    set_rows(m, view, right, up, side);
    for (i = 0; i < 4; i++) {
        vu0_q out[1];
        do {
            p = m;
        } while (0);
        out[0] = vu0_turn4_row(D_003A7710[i], m[0], p[1], p[2], p[3], acc);
        D_00222910[i] = out[0];
    }
}

/* Draws a spark in the owner's colour at six of the object's parts, each turned by a random angle. */
void func_L05_0046AAD0(Moby *moby) {
    if (moby->vars != 0) {
        s32 color = func_00453C68(D_003B7D60[moby->vars->owner->team].color | 0x80000000, 0x80808080, 0.1f);
        s32 i;

        func_0044D2B8(&D_00222910, 0, 1, 1);
        func_0044D538(&D_00222910, 11);
        D_00222914[0] = color;
        D_00222914[1] = color;
        D_00222914[2] = color;
        D_00222914[3] = color;
        func_00453718(D_00222918, entry(D_003A7750, 3), 0x20);
        for (i = 0; i < 6; i++) {
            vu0_q place;

            part_place(&place, moby, i + 9);
            place_turned(&place, 0.3f, 0.2f, func_00472690());
            func_0044DAB0(&D_00222910, 1);
        }
    }
}
