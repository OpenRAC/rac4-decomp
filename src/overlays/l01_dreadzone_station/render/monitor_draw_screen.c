/* cflags: -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

typedef struct {
    s32 pad0[2];
    f32 scroll;
    s32 padC;
    f32 top;
    f32 height;
    s32 texture;
    s32 color;
    s32 shine;
    s32 pad24[3];
    vu0_q offset;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 size;
} Class;

typedef struct {
    u8 pad00[0x24];
    Class *kind;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
} Moby;

extern struct { vu0_q *list; } quad_corners;
extern struct { s32 *list; } quad_colors;
extern struct { TexCoord *list; } quad_uvs;
extern u64 offscreen_target_tex0;
extern u8 strip_texcoord_sets[];
extern u64 texture_cache_get_tex0(s32, s32);
extern void gs_set_tex0_cached(void *, u64);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);

/* One entry of a table of four texture coordinates each. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

static __inline__ void set_colors(s32 color) {
    quad_colors.list[0] = color;
    quad_colors.list[1] = color;
    quad_colors.list[2] = color;
    quad_colors.list[3] = color;
}

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

static __inline__ void sub_from(vu0_q *v, vu0_q step) {
    *v = vu0_sub_xyz(*v, step);
}

static __inline__ vu0_q scaled(vu0_q v, f32 amount) {
    return vu0_scale_xyz(v, vu0_float_x(amount));
}

/* The two corners on either side of a point. */
static __inline__ void put_edge(s32 k, vu0_q at, vu0_q side) {
    vu0_q corner = at;

    add_to(&corner, side);
    quad_corners.list[k] = corner;
    sub_from(&at, side);
    quad_corners.list[k + 1] = at;
}

/* How far above the middle a fill of 0 to 1 stands. */
static __inline__ f32 level_of(f32 fill, f32 high) {
    return (0.5f - fill) * 2.0f * high;
}

/* Draws the picture on a monitor moby's face in up to three strips split at the scroll position,
   with a dim soft band between them, then an optional faint shine over it. */
void monitor_draw_screen(Moby *moby) {
    Vars *vars = moby->vars;
    s32 parts = 0;
    s32 i;
    f32 scale, wide, high;
    vu0_q center;

    if (vars->scroll - 0.03f > 0.0f) parts = 1;
    if (vars->scroll + 0.03f > 0.0f && vars->scroll - 0.03f < 1.0f) parts |= 2;
    if (vars->scroll + 0.03f < 1.0f) parts |= 4;
    scale = moby->scale / moby->kind->size;
    wide = scale * 0.88f;
    high = scale * 0.68f;
    center = vars->offset;
    center = vu0_add_xyz(center, vu0_scale_xyz(moby->axes[1], vu0_float_x(scale * 0.08f)));
    for (i = 0; i < 3; i++) {
        s32 skip = !((parts >> i) & 1);

        if (!skip) {
            s32 color;
            f32 low, top;

            gs_set_tex0_cached(&quad_corners, vars->texture == 0x7C ? offscreen_target_tex0 : texture_cache_get_tex0(vars->texture, 1));
            gs_set_blend_mode(&quad_corners, i != 1, 1, 1);
            color = i == 1 ? 0x7F1F1F1F : vars->color;
            set_colors(color);
            quad_uvs.list[0].u = quad_uvs.list[2].u = i == 1 ? 0.03f : 0.0f;
            quad_uvs.list[1].u = quad_uvs.list[3].u = i == 1 ? 0.97f : 1.0f;
            low = vars->scroll - 0.03f;
            low = low < 0.0f ? 0.0f : low;
            top = vars->scroll + 0.03f;
            top = top > 1.0f ? 1.0f : top;
            if (i == 0) {
                vu0_q a, b, side;

                quad_uvs.list[0].v = quad_uvs.list[1].v = vars->top;
                quad_uvs.list[2].v = quad_uvs.list[3].v = low * vars->height;
                a = center;
                add_to(&a, scaled(moby->axes[2], high));
                side = scaled(moby->axes[0], wide);
                put_edge(0, a, side);
                b = center;
                add_to(&b, scaled(moby->axes[2], level_of(low, high)));
                put_edge(2, b, side);
            } else if (i == 1) {
                vu0_q a, b, side;

                quad_uvs.list[0].v = quad_uvs.list[1].v = low * vars->height;
                quad_uvs.list[2].v = quad_uvs.list[3].v = top * vars->height;
                a = center;
                add_to(&a, scaled(moby->axes[2], level_of(low, high)));
                side = scaled(moby->axes[0], wide);
                put_edge(0, a, side);
                b = center;
                add_to(&b, scaled(moby->axes[2], level_of(top, high)));
                put_edge(2, b, side);
            } else {
                vu0_q a, b, side;

                quad_uvs.list[0].v = quad_uvs.list[1].v = top * vars->height;
                quad_uvs.list[2].v = quad_uvs.list[3].v = vars->height;
                a = center;
                add_to(&a, vu0_scale_here(moby->axes[2], vu0_float_x(level_of(top, high))));
                side = scaled(moby->axes[0], wide);
                b = center;
                sub_from(&b, vu0_scale_here(moby->axes[2], vu0_float_x(high)));
                put_edge(0, a, side);
                put_edge(2, b, side);
            }
            draw_buffers_submit_quad(&quad_corners, 1);
        }
    }
    if (vars->shine) {
        vu0_q a, b, side, up;
        vu0_q high_x, wide_x;
        s32 i;
        const TexCoord *from;

        gs_set_texture(&quad_corners, 0x1C);
        gs_set_blend_mode(&quad_corners, 0, 1, 1);
        quad_colors.list[0] = 0x0AFFFFFF;
        quad_colors.list[1] = 0x0AFFFFFF;
        quad_colors.list[2] = 0x0AFFFFFF;
        quad_colors.list[3] = 0x0AFFFFFF;
        high_x = vu0_float_x(high);
        wide_x = vu0_float_x(wide);
        from = (const TexCoord *)entry(strip_texcoord_sets, 1);
        for (i = 0; i < 4; i++, from++) {
            quad_uvs.list[i].u = from->u;
            quad_uvs.list[i].v = from->v * 2.2f;
        }
        a = b = center;
        up = vu0_scale_xyz(moby->axes[2], high_x);
        side = vu0_scale_xyz(moby->axes[0], wide_x);
        a = vu0_add_xyz(a, up);
        quad_corners.list[0] = vu0_add_xyz(a, side);
        quad_corners.list[1] = vu0_sub_xyz(a, side);
        b = vu0_sub_xyz(b, up);
        quad_corners.list[2] = vu0_add_xyz(b, side);
        quad_corners.list[3] = vu0_sub_xyz(b, side);
        draw_buffers_submit_quad(&quad_corners, 1);
    }
}
