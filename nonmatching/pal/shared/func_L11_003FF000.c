/* cflags: @divpad -mvu0-use-vf0-vf7 */
/* PAL near miss. SIZE ours 1200 / disc 1208.
 * Check: python3 tools/check_func.py --version pal func_L11_003FF000 nonmatching/pal/shared/func_L11_003FF000.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad10[0x40];
} Trail;

typedef struct {
    vu0_q target;
    vu0_q velocity;
    vu0_q f20;
    vu0_q basis[3];
    f32 f60;
    u8 pad64[0xC];
    vu0_q points[0x18];
    Trail trail;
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
    void (*start)(vu0_q *, s32, f32, f32);
} Effect;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} Axes;

typedef struct {
    s32 f[4];
    u32 color;
} Style;

extern vu0_q *D_L00_00222350;
extern struct {
    u32 *colors;
    void *texcoords;
} D_L00_00222354;
extern u8 D_004B1210[];
extern vu0_q D_L00_0022CAC0[];
extern Axes D_L11_0022CF90[];
extern s32 D_0021DE24;
extern s32 D_0021DE40;
extern vu0_q D_003CFFF0[];
extern s32 D_00221388;
extern Style D_L11_0039C8A8;

extern Effect *func_0046DD08(s32, s32, s32);
extern s32 func_00454480(s32, s32, f32);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044E158(void *, s32);
extern void func_00453F30(void *, const void *, u32);
extern void func_L00_005B89A0(s32 *, vu0_q *, s32, s32, s32, s32, f32);
extern s32 func_00475F88(s32, s32, f32);
extern void func_L01_0055C9B0(void *, void *);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* v scaled to a length; a zero vector stays zero. */
static __inline__ vu0_q resize(vu0_q v, f32 length) {
    vu0_q saved[2];

    v = vu0_resize_copy_in(v, length, saved);
    return v;
}

/* The quadword at p. */
static __inline__ vu0_q load(const vu0_q *p) {
    return *p;
}

/* The point v moved by the matrix m. */
static __inline__ void transform(vu0_q *out, const vu0_q *m, vu0_q v) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, load(m), m[1], m[2], m[3], acc);
    *out = r[0];
}

/* Cross product of a and b with the caller's ACC variable; w comes from old. */
static __inline__ vu0_q cross(vu0_q old, vu0_q a, vu0_q b, s32 *acc) {
    old = vu0_cross_acc(old, a, b, *acc);
    return old;
}

/* v with length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_normalize(&v);
    return v;
}

/* The matrix of a sprite that faces the camera. */
static __inline__ void face_camera(vu0_q *m, const vu0_q *at, f32 depth) {
    vu0_q eye, row, view, side, up, right, high, base;
    s32 acc;

    eye = vu0_sub_xyz(D_L00_0022CAC0[0], *at);
    row = D_L11_0022CF90[D_0021DE24].rows[0];
    view = eye;
    side = cross(view, row, view, &acc);
    up = cross(side, view, side, &acc);
    right = unit(side);
    high = unit(up);
    vu0_resize_into(base, eye, depth);
    eye = vu0_add_xyz(base, *at);
    base = eye;
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    m[0] = view;
    m[1] = right;
    m[2] = high;
    m[3] = base;
}

/* Draws one textured quad at pos that faces the camera. */
static __inline__ void draw_quad(const vu0_q *pos, f32 length) {
    vu0_q m[4];
    s32 i;

    face_camera(m, pos, length);
    for (i = 0; i < 4; i++) {
        transform(&D_L00_00222350[i], m, D_003CFFF0[i]);
    }
    func_0044E158(&D_L00_00222350, 1);
}

/* Three axes of a matrix, with no place yet. */
static __inline__ void set_basis(vu0_q *m, const vu0_q *basis) {
    m[0] = basis[0];
    m[1] = basis[1];
    m[2] = basis[2];
    vu0_store_axis(&m[3]);
}

/* Draws a meteor: its flash, the glow around it, its flame and its trail. */
void func_L11_003FF000(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m[4];
    Effect *effect;
    vu0_q *axes;
    f32 size, phase;
    s32 color;

    if (moby->state == 1 || moby->state == 2 || moby->state == 4 || moby->state == 5) {
        effect = func_0046DD08(0x2620, 0, 8);
        if (effect != 0) {
            set_basis(m, moby->basis);
            if (moby->state == 4 || moby->state == 5) {
                m[3] = vars->f20;
            } else {
                m[3] = moby->position;
            }
            effect->start(m, 3, vars->f60, moby->angle[2]);
        }
    }
    if (moby->state != 6) {
        if (moby->state == 1) {
            size = vars->f60;
        } else {
            size = 1.0f;
            if (moby->state == 5) {
                size = vars->f60;
            }
        }
        color = func_00454480(0, 0x80102080, size);
        func_0044DBE0(&D_L00_00222350, 0x3B);
        func_0044D960(&D_L00_00222350, 2, 1, 1);
        D_L00_00222354.colors[0] = color;
        D_L00_00222354.colors[1] = color;
        D_L00_00222354.colors[2] = color;
        D_L00_00222354.colors[3] = color;
        func_00453F30(D_L00_00222354.texcoords, entry(D_004B1210, 3), 0x20);
        draw_quad(&vars->target, 0.0f);
        size *= size;
        phase = (f32)(D_0021DE40 % 25) / 25.0f;
        axes = vars->basis;
        set_basis(m, axes);
        m[3] = vu0_sub_xyz(vars->target, vu0_scale_xyz(axes[2], vu0_const_x(0x3F733333)));
        color = func_00454480(0, 0xFF103080, size);
        func_L00_005B89A0(&D_00221388, m, 0x1F, color, 4, 0, phase);
    }
    if (moby->state != 1) {
        s32 alpha;

        D_L11_0039C8A8.color &= 0xFFFFFF;
        if (moby->state == 1 || moby->state == 5) {
            alpha = func_00475F88(0, 0xFF, vars->f60);
        } else {
            alpha = moby->state == 6 ? 0 : 0xFF;
        }
        D_L11_0039C8A8.color |= alpha << 24;
        func_L01_0055C9B0(&D_00221388, &vars->trail);
    }
}
