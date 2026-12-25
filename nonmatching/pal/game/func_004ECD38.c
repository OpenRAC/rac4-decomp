/* cflags: @divpad -G16 -mvu0-use-vf0-vf8 */
/* PAL near miss. BYTES 80/1724 (35 words differ).
 * Check: python3 tools/check_func.py --version pal func_004ECD38 nonmatching/pal/game/func_004ECD38.c --diff */
#include "common.h"
#include "vu0.h"

/* The quad that is being drawn: its corners, colours and texture coordinates. */
typedef struct {
    vu0_q *points;
    s32 *colors;
    f32 *coords;
} DrawContext;

/* Where the camera is and its three axes. */
typedef struct {
    vu0_q position;
    u8 pad10[0x10];
    vu0_q axes[3];
} View;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[8];
    s16 kind;
    u8 padA[0x38 - 0xA];
    f32 lift;
} State;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
} Shape;

extern s32 D_00220A58;
extern DrawContext D_00221370;
extern View D_00229CC0[];
extern State D_00327A60;
extern u8 D_003D0030[];
extern Shape D_003DB5A8[];

extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044E158(void *, s32);
extern void func_00453F30(void *, const void *, u32);
extern void func_004ED3F8(Moby *);

/* Entry i of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 i) {
    return table + i * 0x20;
}

/* 1.0 in the x lane. */
static __inline__ vu0_q one(void) {
    return vu0_const_x(0x3F800000);
}

/* A quad in front of the camera, at a distance; size is half its width and height. */
static __inline__ void place_quad(vu0_q away, vu0_q size) {
    const vu0_q *axes = D_00229CC0[0].axes;
    vu0_q center, corner;
    center = vu0_add_xyz(D_00229CC0[0].position, vu0_scale_xyz(axes[0], away));
    corner = center;
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], size));
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[2], size));
    D_00221370.points[0] = corner;
    corner = center;
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], size));
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[2], size));
    D_00221370.points[1] = corner;
    corner = center;
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], size));
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[2], size));
    D_00221370.points[2] = corner;
    corner = center;
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], size));
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[2], size));
    D_00221370.points[3] = corner;
}

/* One colour for all four corners. */
static __inline__ void set_colors(s32 color) {
    D_00221370.colors[0] = color;
    D_00221370.colors[1] = color;
    D_00221370.colors[2] = color;
    D_00221370.colors[3] = color;
}

/* The texture coordinates of the whole texture. */
static __inline__ void set_coords(void) {
    func_00453F30(D_00221370.coords, entry(D_003D0030, 3), 0x20);
}

/* Draws the quad with a texture and a blend mode. */
static __inline__ void draw_quad(s32 texture, s32 blend) {
    func_0044DBE0(&D_00221370, texture);
    func_0044D960(&D_00221370, blend, 1, 1);
    func_0044E158(&D_00221370, 1);
}

/* A quad at a point, along two axes; size is half its width and height. */
static __inline__ void place_at(const vu0_q *at, const vu0_q *axes, vu0_q size) {
    vu0_q corner;

    corner = *at;
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[0], size));
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], size));
    D_00221370.points[0] = corner;
    corner = *at;
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[0], size));
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], size));
    D_00221370.points[1] = corner;
    corner = *at;
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[0], size));
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], size));
    D_00221370.points[2] = corner;
    corner = *at;
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[0], size));
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], size));
    D_00221370.points[3] = corner;
}

static __inline__ void unit_to(vu0_q *out, vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    *out = r;
}

static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* vu0_spin_acc with vmsubaw for vmaddaw: the turn of vu0_spin_back with the caller's variable for ACC. */
#define vu0_spin_back_acc(v, q, acc)                                        \
    __extension__({                                                         \
        vu0_q v_ = (v), q_ = (q), t_;                                       \
        __asm__("vopmula.xyz ACC, %1, %2" : "=l"(acc) : "j"(q_), "j"(v_));  \
        __asm__("vmsubaw.xyz ACC, %1, %2w" : "+l"(acc) : "j"(v_), "j"(q_)); \
        __asm__("vopmsub.xyz %0, %1, %2" : "=j"(t_) : "j"(v_), "j"(q_), "l"(acc));\
        __asm__("vopmula.xyz ACC, %1, %2" : "+l"(acc) : "j"(q_), "j"(t_));  \
        __asm__("vmaddaw.xyz ACC, %1, $vf0w" : "+l"(acc) : "j"(v_));        \
        __asm__("vopmsub.xyz %0, %1, %2" : "+j"(v_) : "j"(t_), "j"(q_), "l"(acc));\
        v_;                                                                 \
    })

static __inline__ void get_axes(vu0_q *m) {
    const vu0_q *axes = D_00229CC0[0].axes;

    m[0] = axes[0];
    m[1] = axes[1];
    m[2] = axes[2];
}

static __inline__ vu0_q behind(vu0_q size) {
    const vu0_q *axes = D_00229CC0[0].axes;

    vu0_q away = vu0_scale_xyz(axes[2], size);

    return vu0_sub_xyz(D_00229CC0[0].position, away);
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return vu0_read_x(saved[0]);
}

static __inline__ void draw_marker(Moby *moby) {
    vu0_q m[3];
    vu0_q eye, center, two, at;
    s32 kind;
    f32 height, reach, lift;
    const Shape *shape;

    get_axes(m);
    kind = D_00327A60.kind;
    reach = D_003DB5A8[kind].fC + 1.5f;
    height = D_003DB5A8[kind].f8 + -0.5f;
    height += D_00327A60.lift * reach;
    {
        s32 vf15, acc;
        vu0_q r, *p = &r, *front = &m[0];
        vu0_q lanes = vu0_c60_apart(-0.17453292f, vf15);
        vu0_q quat = vu0_sub_y_w(vu0_axis_xyz(m[1], lanes), vu0_clear(), lanes);

        r = vu0_spin_back_acc(m[0], vu0_scale(quat, vu0_root2_x()), acc);
        vu0_normalize_sum(p, vu0_sum_acc(vu0_mul(r, r), vu0_ones(), acc));
        *front = r;
    }
    {
        vu0_q *side = &m[2];

        *side = unit_of(cross(m[0], m[1]));
    }
    center = at = moby->position;
    center = vu0_add_xyz(center, vu0_scale_xyz(m[0], vu0_const_x(0xBF000000)));
    center = vu0_add_xyz(center, vu0_sub_xyz(vu0_scale_xyz(m[2], vu0_float_x(height)), vu0_scale_xyz(m[2], vu0_load_x_spilled(D_003DB5A8[kind].f4))));
    eye = unit_of(vu0_sub_xyz(behind(one()), center));
    if (dot(eye, m[2]) < 0.0f) {
        m[0] = vu0_neg_xyz(eye);
    }
    D_00220A58 |= 1;
    two = vu0_const_x(0x40000000);
    at = vu0_add_xyz(center, vu0_scale_xyz(m[2], vu0_const_x(0x3D75C28F)));
    place_at(&at, m, two);
    set_coords();
    set_colors(0xFF20B020);
    draw_quad(0x16, 1);
    at = center;
    place_at(&at, m, two);
    set_coords();
    set_colors(0x80000000);
    draw_quad(0x16, 4);
}

void func_004ECD38(Moby *moby) {
    vu0_q size = one();

    place_quad(vu0_const_x(0x3F000000), size);
    set_coords();
    set_colors(0);
    draw_quad(0x16, 1);
    draw_marker(moby);
    func_004ED3F8(moby);
}
