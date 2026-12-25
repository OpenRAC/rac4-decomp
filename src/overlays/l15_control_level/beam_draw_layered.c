/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x69];
    u8 kind;
} Moby;

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

f32 beam_brightness = 0.0f;

extern s32 D_002202F8;
extern vu0_q *D_00222490;
extern struct {
    s32 *colors;
    void *texcoords;
} D_00222494;
extern vu0_q D_0022CCC0;
extern vu0_q D_0022CCE0[];
extern u8 D_003AAEA0[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);

static __inline__ void add_to(vu0_q *to, vu0_q step) {
    *to = vu0_add_xyz(*to, step);
}

static __inline__ void set_xyz(vu0_q *to, vu0_q v) {
    *to = vu0_set_xyz(*to, v);
}

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Gives the four corners of a sheet one colour. */
static __inline__ void set_colors(s32 color) {
    D_00222494.colors[0] = color;
    D_00222494.colors[1] = color;
    D_00222494.colors[2] = color;
    D_00222494.colors[3] = color;
}

/* Draws a beam between two points as three strips, each a little nearer to the camera; its brightness fades out. */
void beam_draw_layered(Moby *moby, f32 power, s32 frame, vu0_q from, vu0_q to) {
    s32 outer, middle, inner;
    vu0_q *points;
    vu0_q near_from, near_to, mid_from, mid_to;
    vu0_q push, shift;
    vu0_q side;
    f32 scroll;
    s32 acc;

    if (power < 1.0f) {
        beam_brightness = power;
    } else {
        beam_brightness *= 0.8f;
    }
    if (moby->kind == 3) {
        outer = ((s32)(beam_brightness * 31.0f) << 24) | 0xFF113F;
        middle = ((s32)(beam_brightness * 63.0f) << 24) | 0xF77F3F;
        inner = ((s32)(beam_brightness * 255.0f) << 24) | 0x8F3F1F;
    } else {
        outer = ((s32)(beam_brightness * 31.0f) << 24) | 0xFF0000;
        middle = ((s32)(beam_brightness * 63.0f) << 24) | 0xFF0000;
        inner = ((s32)(beam_brightness * 255.0f) << 24) | 0xFF0000;
    }
    gs_set_blend_mode(&D_00222490, 1, 1, 1);
    gs_set_texture(&D_00222490, 16);
    set_colors(outer);
    copy_aligned(D_00222494.texcoords, entry(D_003AAEA0, 3), 0x20);
    points = D_00222490;
    points[0] = vu0_set_xyz(points[0], from);
    points[2] = vu0_set_xyz(points[2], to);
    push = vu0_resize_own(vu0_sub_xyz(D_0022CCC0, from), 0.2f);
    near_from = push;
    points[0] = vu0_add_xyz(points[0], near_from);
    push = vu0_resize_own(vu0_sub_xyz(D_0022CCC0, to), 0.2f);
    near_to = push;
    push = points[2];
    push = vu0_add_xyz(push, near_to);
    points[2] = push;
    set_xyz(&points[1], points[0]);
    set_xyz(&points[3], points[2]);
    side = vu0_scale_xyz(D_0022CCE0[2], vu0_float_x(power * 5.0f));
    points[0] = vu0_sub_xyz(points[0], side);
    points[1] = vu0_add_xyz(points[1], side);
    points[2] = vu0_sub_xyz(points[2], side);
    points[3] = vu0_add_xyz(points[3], side);
    D_002202F8 |= 1;
    draw_buffers_submit_quad(&D_00222490, 1);
    gs_set_texture(&D_00222490, 16);
    set_colors(middle);
    points[0] = vu0_set_xyz(points[0], from);
    points[2] = vu0_set_xyz(points[2], to);
    shift = vu0_resize_at(&near_from, 0.275f);
    mid_from = shift;
    points[0] = vu0_add_xyz(points[0], mid_from);
    shift = vu0_resize_at(&near_to, 0.275f);
    mid_to = shift;
    shift = points[2];
    shift = vu0_add_xyz(shift, mid_to);
    points[2] = shift;
    set_xyz(&points[1], points[0]);
    set_xyz(&points[3], points[2]);
    side = vu0_scale_xyz(D_0022CCE0[2], vu0_float_x(power * 2.4f));
    points[0] = vu0_sub_xyz(points[0], side);
    points[1] = vu0_add_xyz(points[1], side);
    points[2] = vu0_sub_xyz(points[2], side);
    points[3] = vu0_add_xyz(points[3], side);
    D_002202F8 |= 1;
    draw_buffers_submit_quad(&D_00222490, 1);
    gs_set_texture(&D_00222490, 44);
    set_colors(inner);
    points[0] = vu0_set_xyz(points[0], to);
    points[2] = vu0_set_xyz(points[2], from);
    add_to(&points[2], vu0_resize_at_acc(&mid_from, 0.29f, &acc));
    add_to(&points[0], vu0_resize_at_acc(&mid_to, 0.29f, &acc));
    set_xyz(&points[1], points[0]);
    set_xyz(&points[3], points[2]);
    side = vu0_scale_xyz(D_0022CCE0[2], vu0_float_x(power * 0.5f));
    points[0] = vu0_sub_xyz(points[0], side);
    points[1] = vu0_add_xyz(points[1], side);
    points[2] = vu0_sub_xyz(points[2], side);
    points[3] = vu0_add_xyz(points[3], side);
    D_002202F8 |= 1;
    scroll = frame * 0.06f;
    if (scroll > 8.0f) {
        scroll -= (f32)((s32)(scroll * 0.125f) << 3);
    }
    ((TexCoord *)D_00222494.texcoords)[0].u = scroll + 0.0f;
    ((TexCoord *)D_00222494.texcoords)[1].u = scroll + 0.0f;
    ((TexCoord *)D_00222494.texcoords)[2].u = scroll + 1.0f;
    ((TexCoord *)D_00222494.texcoords)[3].u = scroll + 1.0f;
    D_00222494.colors[0] = inner & 0xFFFFFF;
    D_00222494.colors[1] = inner & 0xFFFFFF;
    draw_buffers_submit_quad(&D_00222490, 1);
}
