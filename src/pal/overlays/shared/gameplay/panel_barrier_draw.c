/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q axes[3];
} Target;

typedef struct {
    s32 f0;
    Target *owner;
    f32 half_size;
    f32 alpha;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

extern s32 game_frame_count;
extern s32 current_level;
extern vu0_q *quad_corners[2];
extern s32 *quad_colors[2];
extern TexCoord *quad_uvs[2];
extern u8 strip_texcoord_sets[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);

/* How far a counter is through its cycle. */
static __inline__ f32 cycle(s32 time, s32 length) {
    return (f32)(time % length) / (f32)length;
}

/* Moves a picture on the square. */
static __inline__ void place_picture(const TexCoord *corners, f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        quad_uvs[0][i].u = corners[i].u + u;
        quad_uvs[0][i].v = corners[i].v + v;
    }
}

/* An entry of a table of 0x20 byte entries. */
static __inline__ TexCoord *entry(u8 *table, s32 index) {
    return (TexCoord *)(table + index * 0x20);
}

/* One gray for the four corners. */
static __inline__ void set_colors(f32 alpha) {
    s32 color = ((s32)alpha << 24) | 0x101010;

    quad_colors[0][0] = color;
    quad_colors[0][1] = color;
    quad_colors[0][2] = color;
    quad_colors[0][3] = color;
}

/* Draws a shield: a square on either side of its owner, with a picture that runs along it. */
void panel_barrier_draw(Moby *moby) {
    Vars *vars = moby->pvars;
    Target *owner;
    vu0_q x, y, z, middle, size, twice;
    f32 time;
    s32 period;

    owner = vars->owner;
    gs_set_texture_pal(quad_corners, 0xD);
    x = owner->axes[0];
    size = vu0_load_x(vars->half_size);
    z = vu0_scale_xyz(owner->axes[2], size);
    x = vu0_scale_xyz(x, size);
    y = vu0_scale_xyz(owner->axes[1], size);
    middle = vu0_add_xyz(owner->position, z);
    middle = vu0_add_xyz(middle, x);
    period = 150;
    quad_corners[0][0] = vu0_add_xyz(middle, y);
    quad_corners[0][1] = vu0_sub_xyz(middle, y);
    middle = vu0_add_xyz(vu0_sub_xyz(owner->position, z), x);
    quad_corners[0][2] = vu0_add_xyz(middle, y);
    quad_corners[0][3] = vu0_sub_xyz(middle, y);
    time = cycle(game_frame_count, period);
    gs_set_blend_mode(quad_corners, 1, 1, 1);
    if (current_level == 6 || current_level == 0x1A || current_level == 0x2E || current_level == 0x42) {
        set_colors(vars->alpha * 191.0f);
    } else {
        set_colors(vars->alpha * 223.0f);
    }
    place_picture(entry(strip_texcoord_sets, 3), 0.0f, time);
    draw_buffers_submit_quad_pal(quad_corners, 1);
    twice = vu0_scale_xyz(x, vu0_const_x(0x40000000));
    quad_corners[0][0] = vu0_sub_xyz(quad_corners[0][0], twice);
    quad_corners[0][1] = vu0_sub_xyz(quad_corners[0][1], twice);
    quad_corners[0][2] = vu0_sub_xyz(quad_corners[0][2], twice);
    quad_corners[0][3] = vu0_sub_xyz(quad_corners[0][3], twice);
    place_picture(entry(strip_texcoord_sets, 4), 0.0f, time);
    draw_buffers_submit_quad_pal(quad_corners, 1);
}
