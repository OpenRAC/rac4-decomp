/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[8];
    s16 kind;
    u8 fA;
    u8 padB;
    s32 place;
} CommandRequest;

typedef struct {
    s32 texture;
    s32 color;
    u8 pad08[0x18];
} Info;

typedef struct {
    vu0_q rows[3];
    vu0_q position;
    u8 pad40[0x40];
} Place;

extern vu0_q *D_00221270;
extern struct {
    s32 *colors;
    void *texcoords;
} ribbon_strip_colors;
extern Place *level_cuboids;
extern s32 game_frame_count;
extern vu0_q camera_view_axes[3];
extern Info notice_types[];
extern vu0_q billboard_corner_offsets[];
extern u8 billboard_texture_coords[];
extern CommandRequest *moby_get_command_request(Moby *);
extern f32 math_sin(f32);
extern void gs_set_texture_by_lookup(void *, s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *, s32);

/* An entry of a table of texture coordinates. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* The point at v turned and moved by m. */
static __inline__ void put_at(vu0_q *out, const vu0_q *v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(*v, m);
    *out = r[0];
}

/* Makes the matrix of a sprite in the plane of the screen. */
static __inline__ void place_flat(const vu0_q *at, f32 size, f32 depth, vu0_q *m) {
    vu0_q view = camera_view_axes[0];
    vu0_q side = camera_view_axes[1];
    vu0_q up = camera_view_axes[2];
    vu0_q base;

    side = vu0_scale_xyz(side, vu0_float_x(size));
    up = vu0_scale_xyz(up, vu0_float_x(size));
    base = vu0_resize_at(&view, depth);
    base = vu0_add_xyz(base, *at);
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows(m, view, side, up, base);
}

/* Moves a point up by half a unit. */
static __inline__ void raise(vu0_q *point) {
    *point = vu0_add_z(*point, vu0_const_x(0x3F000000));
}

/* Draws the pulsing mark over the place that a moby is asked to go to. */
void moby_draw_request_marker(Moby *moby) {
    CommandRequest *request = moby_get_command_request(moby);
    s32 texture, color;
    f32 alpha;
    vu0_q point;
    vu0_q m[4];
    s32 i;

    if (request == 0 || request->place < 0 || request->kind != 2 || !request->fA) {
        return;
    }
    texture = notice_types[request->kind].texture;
    if (texture == 0) {
        return;
    }
    color = notice_types[request->kind].color;
    alpha = (math_sin((f32)(game_frame_count % 90) / 90.0f * 6.2831855f - 3.1415927f) + 1.0f) * 0.5f * 191.0f + 64.0f;
    color = (color & 0xFFFFFF) | ((s32)alpha << 24);
    point = level_cuboids[request->place].position;
    raise(&point);
    gs_set_texture_by_lookup(&D_00221270, texture, 0);
    gs_set_blend_mode(&D_00221270, 0, 1, 1);
    ribbon_strip_colors.colors[0] = color;
    ribbon_strip_colors.colors[1] = color;
    ribbon_strip_colors.colors[2] = color;
    ribbon_strip_colors.colors[3] = color;
    copy_aligned(ribbon_strip_colors.texcoords, entry(billboard_texture_coords, 3), 0x20);
    place_flat(&point, 1.0f, -0.5f, m);
    for (i = 0; i < 4; i++) {
        put_at(&D_00221270[i], &billboard_corner_offsets[i], m);
    }
    draw_buffers_submit_quad(&D_00221270, 1);
}
