/* Not matching yet: SIZE ours 1200 / disc 1208 (tools/try_func.py func_L11_003FE6D0 --diff). Not part of the build. */
/* cflags: @divpad -G16 -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q *verts;
    s32 *colors;
    void *texcoords;
} DrawContext;

typedef struct {
    vu0_q position;
    u8 pad10[0x460];
} View;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

typedef struct {
    vu0_q target;
    vu0_q velocity;
    vu0_q f20;
    vu0_q basis[3];
    f32 f60;
    u8 pad64[0x1F0 - 0x64];
    u8 trail[0x50];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct {
    s32 f0;
    void (*f4)(vu0_q *, f32, s32, f32);
} Hook;

typedef struct {
    s32 f0[4];
    u32 f10;
    s32 f14;
} Style;

extern s32 D_0021DDB8;
extern DrawContext D_00222510;
extern s32 D_00222528;
extern View D_0022CC80[];
extern Axes D_0022CF10[];
extern s32 D_0021DD9C;
extern Style D_L11_0039C928;
extern vu0_q D_003A4D30[];
extern u8 D_003A4D70[];

extern Hook *func_0046D428(s32, s32, s32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0044D538(void *, s32);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0044DAB0(void *, s32);
extern void func_L00_005B7820(s32 *, vu0_q *, s32, s32, s32, s32, f32);
extern s32 func_004756A8(s32, s32, f32);
extern void func_L01_00559E08(void *, void *);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* A rotation as the first three rows of a matrix. */
static __inline__ void copy_basis(vu0_q *m, const vu0_q *basis) {
    m[0] = basis[0];
    m[1] = basis[1];
    m[2] = basis[2];
    vu0_store_axis(&m[3]);
}

static __inline__ void unit(vu0_q *v, s32 *acc) {
    vu0_normalize_sum(v, vu0_sum_acc(vu0_mul(*v, *v), vu0_ones(), *acc));
}

static __inline__ vu0_q unit_of(vu0_q v, s32 *acc) {
    vu0_q r = v;

    unit(&r, acc);
    return r;
}

/* v scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length, s32 *acc) {
    return vu0_resize_at_acc(&v, length, acc);
}

/* The point v by four rows, the first one by value. */
static __inline__ vu0_q by_rows(vu0_q v, vu0_q first, const vu0_q *m, s32 *acc) {
    return vu0_turn4_row(v, first, m[1], m[2], m[3], *acc);
}

/* Makes the matrix of a sprite of size 1 that faces the camera: axes and centre. */
static __inline__ void place(const vu0_q *at, vu0_q *m) {
    vu0_q eye, row, view, side, up, base, x, y, ahead, right, high;
    s32 acc;

    eye = vu0_sub_xyz(D_0022CC80[0].position, *at);
    row = D_0022CF10[D_0021DD9C].rows[0];
    view = vu0_from_quad(eye);
    side = vu0_cross_acc(view, row, view, acc);
    up = vu0_cross_acc(side, view, side, acc);
    x = unit_of(side, &acc);
    y = unit_of(up, &acc);
    base = vu0_resize_at_acc(&eye, 0.0f, &acc);
    base = vu0_add_xyz(base, *at);
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows(m, view, x, y, base);
}

static __inline__ void draw2(const vu0_q *at, vu0_q *m) {
    s32 i, acc;
    const vu0_q *p;
    place(at, m);
    for (i = 0, p = m; i < 4; i++) {
        vu0_q out[1];

        out[0] = vu0_turn4_row(D_003A4D30[i], m[0], p[1], p[2], p[3], acc);
        D_00222510.verts[i] = out[0];
    }
}
/* The four corners of a sprite of size 1 that faces the camera. */
static __inline__ void draw(const vu0_q *at) {
    vu0_q m[4];
    s32 i, acc;
    const vu0_q *p;

    p = m;
    place(at, m);
    for (i = 0; i < 4; i++) {
        vu0_q out[1];

        out[0] = vu0_turn4_row(D_003A4D30[i], m[0], p[1], p[2], p[3], acc);
        D_00222510.verts[i] = out[0];
    }
}

static __inline__ vu0_q behind(const vu0_q *at, const vu0_q *basis) {
    return vu0_sub_xyz(*at, vu0_scale_xyz(basis[2], vu0_const_x(0x3F733333)));
}

static __inline__ void copy(vu0_q *out, const vu0_q *in) {
    *out = *in;
}
static __inline__ void store(vu0_q *out, vu0_q v) {
    *out = v;
}
/* Draws a falling meteor: its model, a glow that faces the camera, the flame behind it, and its trail. */
void func_L11_003FE6D0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m[4];

    if (moby->state == 1 || moby->state == 2 || moby->state == 4 || moby->state == 5) {
        Hook *hook = func_0046D428(0x2620, 0, 8);

        if (hook != 0) {
            copy_basis(m, moby->basis);
            if (moby->state == 4 || moby->state == 5) {
                copy(&m[3], &vars->f20);
            } else {
                copy(&m[3], &moby->position);
            }
            hook->f4(m, vars->f60, 3, moby->angle[2]);
        }
    }
    if (moby->state != 6) {
        f32 fade;
        s32 color;

        if (moby->state == 1) {
            fade = vars->f60;
        } else {
            fade = 1.0f;
            if (moby->state == 5) {
                fade = vars->f60;
            }
        }
        color = func_00453C68(0, 0x80102080, fade);
        func_0044D538(&D_00222510, 0x3B);
        func_0044D2B8(&D_00222510, 2, 1, 1);
        D_00222510.colors[0] = color;
        D_00222510.colors[1] = color;
        D_00222510.colors[2] = color;
        D_00222510.colors[3] = color;
        func_00453718(D_00222510.texcoords, entry(D_003A4D70, 3), 0x20);
        draw(&vars->target);
        func_0044DAB0(&D_00222510, 1);
        {
            f32 age = (D_0021DDB8 % 30) / 30.0f;

            copy_basis(m, vars->basis);
            m[3] = behind(&vars->target, vars->basis);
            color = func_00453C68(0, 0xFF103080, fade * fade);
            func_L00_005B7820(&D_00222528, m, 0x1F, color, 4, 0, age);
        }
    }
    if (moby->state != 1) {
        s32 alpha;

        D_L11_0039C928.f10 &= 0xFFFFFF;
        if (moby->state == 1 || moby->state == 5) {
            alpha = func_004756A8(0, 0xFF, vars->f60);
        } else {
            alpha = moby->state == 6 ? 0 : 0xFF;
        }
        D_L11_0039C928.f10 |= alpha << 24;
        func_L01_00559E08(&D_00222528, vars->trail);
    }
}
