/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_11.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x34];
    s32 life;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern void *D_00222518;
extern vu0_q camera_view_axes[];
extern vu0_q billboard_corner_offsets[4];
extern u8 quad_texcoord_sets[][0x20];
extern void gs_set_texture(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);
extern s32 timer_tick(s32 *);

/* The sizes of the two sheets, a quadword each. */
static __inline__ vu0_q large_size(void) {
    return vu0_const_x(0x41A00000); /* 20.0f */
}

/* Side scale of the smaller sheet, 10. */
static __inline__ vu0_q small_size(void) {
    return vu0_const_x(0x41200000); /* 10.0f */
}

/* Places a frame of the camera's axes at a point, moved towards the camera, with the two side axes scaled. */
static __inline__ void place_frame(vu0_q *m, const vu0_q *pos, f32 near, vu0_q size) {
    vu0_q front = camera_view_axes[0], side = camera_view_axes[1], up = camera_view_axes[2];
    vu0_q place;

    side = vu0_scale_xyz(side, size);
    up = vu0_scale_xyz(up, size);
    place = vu0_resize_own(front, near);
    place = vu0_add_xyz(place, *pos);
    place = vu0_set_w(place, vu0_w_bits(0x3F800000));
    m[0] = front;
    m[1] = side;
    m[2] = up;
    m[3] = place;
}

/* Loads one of the sets of texture coordinates. */
static __inline__ void coords(void *out, s32 kind) {
    copy_aligned(out, quad_texcoord_sets[kind], 0x20);
}

/* Turns one corner into the frame. */
static __inline__ void put(vu0_q *out, vu0_q corner, const vu0_q *m) {
    vu0_q point[1];

    point[0] = vu0_turn4(corner, m);
    *out = point[0];
}

/* Draws the two sheets of a glow in front of an object, which fades as its time runs out. */
void fading_glow_sheets_draw_l11(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q m[4];
    u32 color;
    s32 i;

    if (vars->life == 0) {
        return;
    }
    gs_set_texture(&quad_corners, 0x2C);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    coords(D_00222518, 3);
    color = ((s32)(fmin_asm(1.0f, vars->life / 24.0f) * 255.0f) << 24) | 0x7F5050;
    quad_colors[0] = color;
    quad_colors[1] = color;
    quad_colors[2] = color;
    quad_colors[3] = color;
    place_frame(m, &moby->pos, -1.0f, large_size());
    for (i = 0; i < 4; i++) {
        put(&quad_corners[i], billboard_corner_offsets[i], m);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
    place_frame(m, &moby->pos, -1.2f, small_size());
    for (i = 0; i < 4; i++) {
        put(&quad_corners[i], billboard_corner_offsets[i], m);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
    timer_tick(&vars->life);
}
