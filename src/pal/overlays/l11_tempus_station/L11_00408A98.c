/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[0x34];
    s32 timer;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern vu0_q *D_00222590;
extern struct {
    u32 *colors;
    void *texcoords;
} D_L11_00222594;
extern vu0_q D_0022CD20[];
extern vu0_q D_003A4CB0[];
extern u8 D_003A4CF0[];
extern void func_0044DBE0(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void func_0044E158(void *, s32);
extern s32 func_00453CE8(s32 *);

/* A vector scaled to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* Entry i of a table of 32 bytes each. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

/* Sets the rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q at) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = vu0_set_w(at, vu0_w_const(0x3F80));
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, vu0_q size) {
    return vu0_scale_xyz(v, size);
}

/* The point at, moved along a direction. */
static __inline__ vu0_q moved(const vu0_q *at, vu0_q way, f32 length) {
    return vu0_add_xyz(resized(way, length), *at);
}

/* Corner i of the square. */
static __inline__ vu0_q corner(s32 i) {
    return D_003A4CB0[i];
}

/* A point through a matrix. */
static __inline__ void turn(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, m[0], m[1], m[2], m[3], acc);
    *out = r[0];
}

static __inline__ void place_square(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q size, const vu0_q *at, f32 length) {
    set_rows(m, x, scaled(y, size), scaled(z, size), moved(at, x, length));
}

/* Draws two glowing squares that face the camera at an object, fading out with its timer, and counts the timer down. */
void func_L11_00408A98(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars->timer != 0) {
        vu0_q m[4];
        vu0_q size;
        s32 i;
        u32 color;

        func_0044DBE0(&D_00222590, 0x2C);
        gs_set_blend_mode(&D_00222590, 1, 1, 1);
        copy_aligned(D_L11_00222594.texcoords, entry(D_003A4CF0, 3), 0x20);
        color = ((s32)(fmin_asm(1.0f, (f32)vars->timer / 20.0f) * 255.0f) << 24) | 0x7F5050;
        D_L11_00222594.colors[0] = color;
        D_L11_00222594.colors[1] = color;
        D_L11_00222594.colors[2] = color;
        D_L11_00222594.colors[3] = color;
        place_square(m, D_0022CD20[0], D_0022CD20[1], D_0022CD20[2], vu0_lit_x(20.0f), &moby->position, -1.0f);
        size = vu0_lit_x(10.0f);
        for (i = 0; i < 4; i++) {
            turn(&D_00222590[i], corner(i), m);
        }
        func_0044E158(&D_00222590, 1);
        place_square(m, D_0022CD20[0], D_0022CD20[1], D_0022CD20[2], size, &moby->position, -1.2f);
        for (i = 0; i < 4; i++) {
            turn(&D_00222590[i], corner(i), m);
        }
        func_0044E158(&D_00222590, 1);
        func_00453CE8(&vars->timer);
    }
}
