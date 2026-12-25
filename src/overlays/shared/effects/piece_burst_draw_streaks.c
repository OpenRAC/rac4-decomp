/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x30];
    vu0_q points[24];
    u8 pad1B0[0x338 - 0x1B0];
    f32 scale;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q rows[3];
} Moby;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 strip_texcoord_sets[];
extern vu0_q camera_position;

static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a streak from the object to each of its 24 points. */
void piece_burst_draw_streaks(Moby *moby) {
    Vars *vars = moby->vars;

    if (vars != 0) {
        u32 colors[4] = {0xFF0000FF, 0xFF0000FF, 0xFF, 0xFF};
        vu0_q saved[2];
        vu0_q point;
        s32 i;

        gs_set_texture(&quad_corners, 0x16);
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        copy_aligned(quad_colors.colors, colors, 0x10);
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        for (i = 0; i < 24; i++) {
            f32 height = 0.0f;
            vu0_q *to, *from;
            vu0_q eye, along;
            vu0_q t, lift, side, near_side, far_side;

            point = vu0_add_xyz(moby->position, vu0_scale_xyz(vu0_turn_xyz(vars->points[i], moby->rows), vu0_load_x(vars->scale)));
            to = &point;
            from = &moby->position;
            eye = vu0_sub_xyz(camera_position, moby->position);
            along = vu0_sub_xyz(point, moby->position);
            t = vu0_cross_xyz(along, eye, along);
            t = vu0_resize_open_in(t, 0.025f, saved);
            side = t;
            set_vec(&t, &eye);
            lift = vu0_resize_copy_in(t, -height, saved);
            t = side;
            t = vu0_add_xyz(t, lift);
            near_side = t;
            far_side = vu0_sub_xyz(lift, side);
            quad_corners[0] = vu0_add_xyz(*from, near_side);
            quad_corners[1] = vu0_add_xyz(*from, far_side);
            quad_corners[2] = vu0_add_xyz(*to, near_side);
            quad_corners[3] = vu0_add_xyz(*to, far_side);
            draw_buffers_submit_quad(&quad_corners, 1);
        }
    }
}
