/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q direction;
    u8 pad10[4];
    f32 length;
    u8 pad18[0x3C - 0x18];
    s32 limited;
    f32 scroll;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void draw_billboard(const vu0_q *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q *D_L00_00222350;
extern struct {
    s32 *colors;
    f32 (*texcoords)[2];
} D_L00_00222354;
extern u8 strip_texcoord_sets_pal[];
extern vu0_q D_L00_0022CAC0;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Gives two corners of the quad one colour and the other two another. */
static __inline__ void set_colors(s32 near, s32 far) {
    D_L00_00222354.colors[0] = near;
    D_L00_00222354.colors[1] = near;
    D_L00_00222354.colors[2] = far;
    D_L00_00222354.colors[3] = far;
}

/* Puts the four corners of a quad along a line, turned to the camera. A macro: saved is the caller's slot for the square lengths. */
#define PLACE_BEAM(from, to, width, height, saved)                          \
    {                                                                       \
        const vu0_q *from_ = from, *to_ = to;                               \
        f32 height_ = height;                                               \
        vu0_q eye = vu0_sub_xyz(D_L00_0022CAC0, *from);                         \
        vu0_q along = vu0_sub_xyz(*to, *from);                              \
        vu0_q t, lift, side, near_side, far_side;                           \
                                                                            \
        t = vu0_cross_xyz(along, eye, along);                               \
        t = vu0_resize_in(t, width, saved);                                 \
        side = t;                                                           \
        set_vec(&t, &eye);                                                  \
        lift = vu0_resize_copy_in(t, -height_, saved);                      \
        t = side;                                                           \
        t = vu0_add_xyz(t, lift);                                           \
        near_side = t;                                                      \
        far_side = vu0_sub_xyz(lift, side);                                 \
        D_L00_00222350[0] = vu0_add_xyz(*from_, near_side);                     \
        D_L00_00222350[1] = vu0_add_xyz(*from_, far_side);                      \
        D_L00_00222350[2] = vu0_add_xyz(*to_, near_side);                       \
        D_L00_00222350[3] = vu0_add_xyz(*to_, far_side);                        \
    }

/* Draws a shot: its core with a scrolling picture, the tail behind it, a coloured streak round both and a glow at its tip. */
void tracer_shot_draw(void *origin, s32 near, s32 far, Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q saved[2];
    struct {
        vu0_q tail, start, end;
    } line;
    f32 back, scroll;
    vu0_q offset;
    s32 i;

    gs_set_texture_pal(&D_L00_00222350, 0x2F);
    gs_set_blend_mode(&D_L00_00222350, 2, 1, 1);
    set_colors(0xFFFFFFFF, 0x40FFFFFF);
    copy_aligned(D_L00_00222354.texcoords, entry(strip_texcoord_sets_pal, 3), 0x20);
    scroll = vars->scroll + 0.120000005f;
    scroll -= cvtsw_asm(cvtws_asm(scroll));
    vars->scroll = scroll;
    for (i = 0; i < 4; i++) {
        D_L00_00222354.texcoords[i][0] += 1.0f - vars->scroll;
    }
    back = -4.0f;
    if (vars->limited != 0 && vars->length < 4.0f) {
        back = -vars->length;
    }
    offset = vu0_resize_copy_in(vars->direction, -0.17f, saved);
    line.start = vu0_add_xyz(offset, moby->position);
    offset = vu0_resize_copy_in(vars->direction, back + -0.17f, saved);
    line.tail = vu0_add_xyz(offset, moby->position);
    offset = vu0_resize_copy_in(vars->direction, back, saved);
    line.end = vu0_add_xyz(line.tail, offset);
    PLACE_BEAM(&line.start, &line.tail, 0.1f, 0.0f, saved);
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
    set_colors(0x40FFFFFF, 0x801010);
    PLACE_BEAM(&line.tail, &line.end, 0.1f, 0.0f, saved);
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
    gs_set_texture_pal(&D_L00_00222350, 0x2A);
    set_colors(near, far);
    copy_aligned(D_L00_00222354.texcoords, entry(strip_texcoord_sets_pal, 3), 0x20);
    PLACE_BEAM(&moby->position, &line.tail, 0.2f, 0.0f, saved);
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
    offset = vu0_resize_copy_in(vars->direction, -0.1f, saved);
    line.start = vu0_add_xyz(offset, moby->position);
    offset = vu0_resize_copy_in(vars->direction, back + -0.1f, saved);
    line.tail = vu0_add_xyz(offset, moby->position);
    PLACE_BEAM(&moby->position, &line.tail, 0.4f, 0.0f, saved);
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
    draw_billboard(&moby->position, 0x13, 0x60804020, 1, 0.3f, 0.08f, rand_angle_pal());
}
