/* cflags: @divpad -mvu0-use-vf0-vf12 */
/* PAL near miss. BYTES 93/2100 (56 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_003D4D78 nonmatching/pal/shared/func_L01_003D4D78.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x50];
    vu0_q place;
} Vars;

typedef struct {
    u8 pad00[0xBC];
    s16 kind;
    u8 padBE[2];
    vu0_q rows[3];
} Parent;

typedef struct {
    u8 pad00[0x10];
    f32 x, y, z, w;
    u8 state;
    u8 pad21[0x6A - 0x21];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[8];
    Parent *parent;
} Moby;

typedef struct {
    vu0_q verts[4];
    u32 colors[4];
    f32 uvs[4][2];
    s64 tags[4];
} Quad;

extern vu0_q *D_L00_00222350;
extern struct {
    u32 *colors;
    void *texcoords;
} D_L00_00222354;
extern s32 D_0021DE40;
extern vu0_q D_L00_0022CAC0;
extern vu0_q D_00229CE0[];
extern vu0_q D_003CFFF0[];
extern u8 D_004B1210[];
extern vu0_q D_L01_003A0CC0[];
extern vu0_q D_L01_003A0DC0[];
extern s16 D_L01_003A0EC0[][4];

/* The corners of the shell, for an object of kind 501 and for the others. */
vu0_q *D_L01_00220CFC = D_L01_003A0CC0;
vu0_q *D_L01_00220D00 = D_L01_003A0DC0;
/* The shell's texture and how far its reflection reaches. */
s32 D_L01_00220D28 = 0x15;
f32 D_L01_00220D2C = 2.0f;

extern s32 func_00475F88(s32, s32, f32);
extern void func_0044DBE0(void *, s32);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_00453F30(void *, const void *, u32);
extern void func_0044E158(void *, s32);
extern void func_0044E200(void *, Quad *, vu0_q *, s32);
extern void func_0044E528(void *, s32, s64, s32);
extern u64 func_004495D8(s32, s32);
extern f32 func_00454448(f32, f32);
extern s32 func_L01_003D4200(Moby *);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* v turned by a unit quaternion. */
#define TURN(v, quat, acc) \
    vu0_spin_acc(v, vu0_scale(quat, vu0_root2_q()), acc)

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

/* v turned and moved by m. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_acc(v, m, &acc);
    return r[0];
}

static __inline__ void set_vec(vu0_q *out, vu0_q v) {
    *out = v;
}

/* The camera's axes turned about the line of sight, the two across it made as long as the size, and a place. */
static __inline__ void face(vu0_q *m, const vu0_q *at, f32 depth, vu0_q size, f32 angle) {
    vu0_q quat = vu0_axis_quat(D_00229CE0[0], angle * 0.5f);
    vu0_q x, y, z;
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 acc, bits, word, q;

    x = TURN(D_00229CE0[0], quat, acc);
    y = TURN(D_00229CE0[1], quat, acc);
    z = TURN(D_00229CE0[2], quat, acc);
    y = vu0_scale_xyz(y, size);
    z = vu0_scale_xyz(z, size);
    weight = vu0_ones();
    product = vu0_mul(x, x);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(-depth));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word));
    r = x;
    __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : );
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out), "=h"(q) : "0"(r), "h"(q));
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(x));
    }
    m[3] = vu0_set_w(vu0_add_xyz(out, *at), vu0_w_const(0x3F80));
    m[1] = y;
    m[2] = z;
    m[0] = x;
}

/* Draws a square that faces the camera, turned about the line of sight. */
static __inline__ void draw_square(const vu0_q *at, f32 depth, vu0_q size, f32 angle) {
    vu0_q m[4];
    s32 i;

    face(m, at, depth, size, angle);
    for (i = 0; i < 4; i++) {
        put_at(&D_L00_00222350[i], &D_003CFFF0[i], m);
    }
    func_0044E158(&D_L00_00222350, 1);
}

/* The four colors of a sprite. */
static __inline__ void set_colors(u32 color) {
    D_L00_00222354.colors[0] = color;
    D_L00_00222354.colors[1] = color;
    D_L00_00222354.colors[2] = color;
    D_L00_00222354.colors[3] = color;
}

/* The axes of an object, as the first three rows of a matrix. */
static __inline__ void copy_axes(vu0_q *m, const vu0_q *axes) {
    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
    vu0_store_axis(&m[3]);
}

/* Whether an object is about to open or opening. */
static __inline__ s32 opening(Moby *moby) {
    return moby->state == 3 || moby->state == 4;
}

/* Draws an object's glow, which grows and fades while it opens, and its shell, which reflects what is around it. */
void func_L01_003D4D78(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars == 0) {
        return;
    }
    if (!opening(moby) || moby->timer < 8) {
        s32 alpha = 0x40;
        u32 color;
        f32 size;

        if (opening(moby)) {
            alpha = func_00475F88(0x40, 0, moby->timer / 8.666667f);
        }
        color = (alpha << 24) | 0x404080;
        size = 0.4f;
        if (opening(moby)) {
            size += moby->timer / 17.0f;
        }
        func_0044DBE0(&D_L00_00222350, 0x59);
        func_0044D960(&D_L00_00222350, 0, 1, 1);
        set_colors(color);
        func_00453F30(D_L00_00222354.texcoords, entry(D_004B1210, 3), 0x20);
        draw_square(&vars->place, 0.0f, vu0_float_x(size), (D_0021DE40 % 60) * 3.14159265f / 30.0f - 3.14159265f);
        func_00453F30(D_L00_00222354.texcoords, entry(D_004B1210, 0), 0x20);
        draw_square(&vars->place, 0.0f, vu0_float_x(size), -((D_0021DE40 % 70) * 3.14159265f / 35.0f) - 3.14159265f);
    }
    if (func_L01_003D4200(moby)) {
        Quad quad;
        vu0_q basis[4];
        vu0_q *points;
        s32 i, j, n;

        for (n = 3; n != -1; n--) {
        }
        quad.tags[1] = func_004495D8(D_L01_00220D28, 1);
        quad.tags[3] = 0x8000000044;
        quad.colors[3] = 0x107F7F7F;
        quad.colors[2] = 0x107F7F7F;
        quad.colors[1] = 0x107F7F7F;
        quad.colors[0] = 0x107F7F7F;
        copy_axes(basis, moby->parent->rows);
        ((f32 *)&basis[3])[2] = moby->z;
        if (moby->parent->kind == 501) {
            points = D_L01_00220D00;
        } else {
            points = D_L01_00220CFC;
        }
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                vu0_q p = turned(points[D_L01_003A0EC0[i][j]], basis);
                vu0_q way;

                set_vec(&quad.verts[j], p);
                way = vu0_sub_xyz(p, D_L00_0022CAC0);
                way = vu0_set_y(way, vu0_float_x(vec_z(way)));
                way = vu0_resize_xy(&way, D_L01_00220D2C);
                quad.uvs[j][0] = vec_x(way) * 0.5f + 0.5f;
                quad.uvs[j][0] = func_00454448(quad.uvs[j][0], 8.0f);
                quad.uvs[j][1] = vec_y(way) * 0.5f + 0.5f;
                quad.uvs[j][1] = func_00454448(quad.uvs[j][1], 8.0f);
            }
            func_0044E200(&D_L00_00222350, &quad, 0, 0);
        }
        func_0044E528(&D_L00_00222350, 0x47, 0x5360B, 0);
    }
}
