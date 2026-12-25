/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u8 pad00[0x170];
    vu0_q f170;
    vu0_q f180;
    u8 pad190[0xC];
    f32 f19C;
    f32 f1A0;
    f32 f1A4;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *fAC;
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void func_0044DBE0(void *, s32);
extern void func_0044E158(void *, s32);
extern vu0_q *D_00222590;
extern struct {
    u32 *colors;
    TexCoord *texcoords;
} D_L15_00222594;
extern u8 D_003AAEA0[];
extern vu0_q D_0022CDC0;

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* A row of the table of texture corners. */
static __inline__ const TexCoord *entry(const u8 *table, s32 index) {
    return (const TexCoord *)(table + index * 0x20);
}

/* Moves a scroll offset on, keeping it below its end. */
static __inline__ void scroll(f32 *offset, f32 step) {
    *offset += step;
    if (*offset >= -6.0f) {
        *offset -= 1.0f;
    }
}

/* Gives the four corners one color. */
static __inline__ void set_color(u32 color) {
    D_L15_00222594.colors[0] = color;
    D_L15_00222594.colors[1] = color;
    D_L15_00222594.colors[2] = color;
    D_L15_00222594.colors[3] = color;
}

/* Scales and moves the four texture corners of a table row. */
static __inline__ void set_corners(const TexCoord *row, f32 scale_u, f32 scale_v, f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_L15_00222594.texcoords[i].u = row[i].u * scale_u + u;
        D_L15_00222594.texcoords[i].v = row[i].v * scale_v + v;
    }
}

/* Draws a strip from one point to another that faces the camera. */
static __inline__ void draw_strip(const vu0_q *from, const vu0_q *to, f32 width, f32 bias) {
    vu0_q saved[2];
    vu0_q eye, along, t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(D_0022CDC0, *from);
    along = vu0_sub_xyz(*to, *from);
    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -bias, saved);
    t = side;
    t = vu0_add_xyz(t, lift);
    near_side = t;
    far_side = vu0_sub_xyz(lift, side);
    D_00222590[0] = vu0_add_xyz(*from, near_side);
    D_00222590[1] = vu0_add_xyz(*from, far_side);
    D_00222590[2] = vu0_add_xyz(*to, near_side);
    D_00222590[3] = vu0_add_xyz(*to, far_side);
    func_0044E158(&D_00222590, 1);
}

/* Draws a beam between two points as two strips whose textures scroll along it. */
void func_L15_004A1BF0(Moby *moby) {
    Vars *vars = moby->fAC;
    f32 scale;

    scroll(&vars->f1A0, 0.24000001f);
    gs_set_blend_mode(&D_00222590, 1, 1, 1);
    func_0044DBE0(&D_00222590, 0x1F);
    set_color(0x80808080);
    scale = vars->f19C * 0.5f;
    scale = fmin_asm(scale, 12.0f);
    set_corners(entry(D_003AAEA0, 1), 1.0f, scale, 0.0f, vars->f1A0);
    draw_strip(&vars->f170, &vars->f180, 0.15f, 0.0f);
    scroll(&vars->f1A4, 0.072000004f);
    gs_set_blend_mode(&D_00222590, 1, 1, 1);
    func_0044DBE0(&D_00222590, 0xE);
    set_color(0x80204080);
    scale = vars->f19C * 0.2f;
    scale = fmin_asm(scale, 12.0f);
    set_corners(entry(D_003AAEA0, 3), scale, 1.0f, vars->f1A4, 0.0f);
    draw_strip(&vars->f170, &vars->f180, 0.9f, 0.0f);
}
