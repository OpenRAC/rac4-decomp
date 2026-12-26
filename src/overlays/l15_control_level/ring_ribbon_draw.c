/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
} Moby;

typedef struct Vars {
    u8 pad00[0x58];
    f32 radius;
    f32 fade;
} Vars;

extern u32 color_mix(u32, u32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    void *texcoords;
} quad_colors;
extern u8 billboard_texture_coords[];
extern vu0_q camera_eye_position;

static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a ring of the radius in pvars around the object as a ribbon of 32 quads, colored by its
   fade value. */
void ring_ribbon_draw(Moby *moby) {
    f32 pair[2];
    vu0_q saved[2];
    struct {
        vu0_q to, from;
    } line;
    s32 vf15;
    s32 i;
    f32 angle;
    Vars *vars = moby->vars;
    u32 color = color_mix(0xFF, 0xFF0000FF, vars->fade);

    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 0xD);
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
    copy_aligned(quad_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
    {
        f32 radius = vars->radius;

        vu0_sin_cos(3.1415927f, pair, vf15);
        line.from = vu0_set_xyz(line.from, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
    }
    line.from = vu0_add_xyz(line.from, moby->position);
    for (i = 0; i < 32; i++) {
        if (i < 31) {
            f32 radius = vars->radius;

            angle = (f32)(i + 1) * 6.2831855f * 0.03125f - 3.1415927f;
            vu0_sin_cos(angle, pair, vf15);
            line.to = vu0_set_xyz(line.to, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
        } else {
            f32 radius = vars->radius;

            vu0_sin_cos(3.1415927f, pair, vf15);
            line.to = vu0_set_xyz(line.to, vu0_pack(vu0_pair_floats(pair[1] * radius, pair[0] * radius), vu0_pair_const(0, 0)));
        }
        line.to = vu0_add_xyz(line.to, moby->position);
        {
            f32 height = 0.0f;
            vu0_q *to = &line.to, *from = &line.from;
            vu0_q eye = vu0_sub_xyz(camera_eye_position, line.from);
            vu0_q along = vu0_sub_xyz(line.to, line.from);
            vu0_q t, lift, side, near_side, far_side;

            t = vu0_cross_xyz(along, eye, along);
            side = vu0_resize_in(t, 0.0666f, saved);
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
        line.from = line.to;
    }
}
