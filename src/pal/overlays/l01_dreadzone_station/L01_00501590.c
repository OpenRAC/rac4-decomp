/* cflags: @divpad -G16 -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 time;
    s32 slow;
    s32 kind;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

typedef struct {
    u32 u;
    u32 v;
} Offset;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} View;

s32 D_00222720__pal[4] = {0, 2, 5, 8};
f32 D_00222730__pal[4] = {1.0f, 1.5f, 0.5f, 0.2f};
s32 D_00222740[4] = {0x80, 0xC0, 0x80, 0};
f32 D_00222750[4] = {0.3f, 0.4f, 0.2f, 0.0f};
extern Offset D_00222768[];
extern s32 D_0021DE24;
extern vu0_q *D_00222C10;
extern struct {
    s32 *colors;
    void *texcoords;
} D_00222C14;
extern vu0_q D_002302C0[4];
extern View D_00230550[4];
extern vu0_q D_003AC880[];
extern u8 D_003AC8C0[];
extern s32 D_003BDD98[];
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044E158(void *, s32);
extern void func_00453F30(void *, const void *, u32);
extern s32 func_00454480(s32, s32, f32);
extern f32 func_00472F70(void);
extern s32 func_00475F88(s32, s32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern void func_L01_00552C00(void *, u64, s32, void *, f32);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Both words of an offset in one register. */
static __inline__ u64 offset_words(Offset offset) {
    return ((u64)offset.v << 32) | offset.u;
}

/* Turns the texture of a sheet about a point. */
static __inline__ void spin(void *sheet, Offset offset, f32 angle) {
    func_L01_00552C00(sheet, offset_words(offset), 4, D_00222C14.texcoords, angle);
}

/* The four corners of a sheet in one colour. */
static __inline__ void paint(s32 color) {
    D_00222C14.colors[0] = color;
    D_00222C14.colors[1] = color;
    D_00222C14.colors[2] = color;
    D_00222C14.colors[3] = color;
}

/* A corner of a sheet of one by one. */
static __inline__ vu0_q corner(s32 index) {
    return D_003AC880[index];
}

/* A corner turned by the four rows of a sheet. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* A vector made one long. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* v less d. */
static __inline__ void take_from(vu0_q *v, vu0_q d) {
    *v = vu0_sub_xyz(*v, d);
}

/* a less b. */
static __inline__ vu0_q minus(vu0_q a, vu0_q b) {
    take_from(&a, b);
    return a;
}

/* Makes the way to the camera the front axis of a sheet. Returns its side axis, across the camera's row up. */
static __inline__ vu0_q start_axes(vu0_q *front, const vu0_q *way, vu0_q up) {
    s32 acc;

    *front = *way;
    return vu0_cross_acc(*front, up, *front, acc);
}

/* Puts the four corners of a sheet that faces the camera, one unit in front of a point. */
static __inline__ void face_camera(const vu0_q *at, f32 width, f32 height) {
    vu0_q m[4];
    vu0_q *rows = m;
    vu0_q way, front, side, top, place;
    s32 i, acc;

    way = minus(D_002302C0[0], *at);
    side = start_axes(&front, &way, D_00230550[D_0021DE24].rows[0]);
    top = vu0_cross_acc(side, front, side, acc);
    side = vu0_resize_at_acc(&side, width, &acc);
    top = vu0_resize_at_acc(&top, height, &acc);
    place = vu0_set_w(vu0_add_xyz(unit(way), *at), vu0_w_bits(0x3F800000));
    set_rows(rows, front, side, top, place);
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        turn(&D_00222C10[i], corner(i), row[0], row);
    }
}

/* Draws the light of a shot: a small sheet that fades in and, for its first frames, a flash that grows, changes its colour
 * and turns at random. */
void func_L01_00501590(Moby *moby) {
    Vars *vars = moby->vars;
    s32 color = D_003BDD98[vars->kind];
    f32 part;

    func_0044D960(&D_00222C10, 0, 2, 1);
    func_00453F30(D_00222C14.texcoords, entry(D_003AC8C0, 3), 0x20);
    if (vars->slow) {
        part = vars->time / 42.0f;
    } else {
        part = vars->time / 17.0f;
    }
    {
        s32 tint = func_00454480(color | 0x80000000, color, part);

        func_0044DBE0(&D_00222C10, 11);
        paint(tint);
        face_camera(&moby->position, 0.4f, 0.6f);
        func_0044E158(&D_00222C10, 1);
    }
    if (vars->time < D_00222720__pal[3]) {
        Offset offset = D_00222768[0];
        s32 next, last, alpha, tint;
        f32 size, width, height;

        for (next = 1; next < 4; next++) {
            if (vars->time < D_00222720__pal[next]) {
                break;
            }
        }
        last = next - 1;
        part = (f32)(vars->time - D_00222720__pal[last]) / (f32)(D_00222720__pal[next] - D_00222720__pal[last]);
        size = func_00475FB0(D_00222730__pal[last], D_00222730__pal[next], part);
        height = size * 1.2f;
        width = size * 0.9f;
        alpha = func_00475F88(D_00222740[last], D_00222740[next], part);
        tint = func_00454480(color, 0xC0C0C0, func_00475FB0(D_00222750[last], D_00222750[next], part)) | (alpha << 24);
        func_0044DBE0(&D_00222C10, 0x31);
        paint(tint);
        face_camera(&moby->position, width, height);
        spin(&D_00222C10, offset, func_00472F70());
        func_0044E158(&D_00222C10, 1);
    }
}
