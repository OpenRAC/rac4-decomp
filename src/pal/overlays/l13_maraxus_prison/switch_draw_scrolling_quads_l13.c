/* cflags: -mvu0-use-vf0-vf5 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_13.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 u, v;
} TexCoord;

/* The draw context: the vertex, color and UV slots of the current primitive. */
typedef struct {
    vu0_q *v;
    s32 *c;
    f32 *t;
} Ctx;

extern Ctx D_L00_00222350;
extern vu0_q *level_cuboids;
extern s32 current_level;
extern s32 game_frame_count;
extern u8 switch_scrolling_quad_uvs[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *context, s32 texture);
extern void draw_buffers_submit_quad_pal(void *context, s32 flags);

static __inline__ void set_colors(s32 color) {
    D_L00_00222350.c[0] = color;
    D_L00_00222350.c[1] = color;
    D_L00_00222350.c[2] = color;
    D_L00_00222350.c[3] = color;
}

/* Draws the quad with a UV pattern that is moved by (u, v). */
static __inline__ void draw_pattern(s32 pattern, f32 u, f32 v) {
    TexCoord *src = (TexCoord *)(switch_scrolling_quad_uvs + pattern * 0x20);
    s32 i;

    for (i = 0; i < 4; i++) {
        D_L00_00222350.t[i * 2] = src->u + u;
        D_L00_00222350.t[i * 2 + 1] = src->v + v;
        src++;
    }
    draw_buffers_submit_quad_pal(&D_L00_00222350, 1);
}

/* Draws a beam: a quad in the object's own plane with two UV patterns that scroll against each other. */
void switch_draw_scrolling_quads_l13(u8 *self) {
    vu0_q *source = level_cuboids + **(s32 **)(self + 0xAC) * 8;
    vu0_q m[4];
    vu0_q edge, side, up;
    s32 period;
    f32 scroll;

    m[0] = source[0];
    m[1] = source[1];
    m[2] = source[2];
    vu0_store_axis(&m[3]);
    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    gs_set_texture_pal(&D_L00_00222350, 13);
    if (current_level == 13 || current_level == 33 || current_level == 53 || current_level == 73) {
        set_colors(0xB0151515);
    } else {
        set_colors(0x90151515);
    }
    up = m[2];
    side = m[1];
    edge = vu0_add_xyz(source[3], up);
    D_L00_00222350.v[0] = vu0_add_xyz(vu0_copy(edge), side);
    D_L00_00222350.v[1] = vu0_sub_xyz(edge, side);
    edge = vu0_sub_xyz(source[3], up);
    D_L00_00222350.v[2] = vu0_add_xyz(vu0_copy(edge), side);
    D_L00_00222350.v[3] = vu0_sub_xyz(edge, side);
    period = 150;
    scroll = (f32)(game_frame_count % period) / period;
    draw_pattern(3, scroll, 0.0f);
    draw_pattern(4, -scroll, 0.0f);
}
