/* cflags: @divpad -G16 -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    vu0_q offset;
    u8 pad10[0x10];
    f32 size;
    f32 second_size;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[4];
    s32 f34;
    u8 pad38[0xC];
    Moby *owner;
    u8 pad48[8];
} Spark;

typedef struct {
    u8 pad00[0x70];
    s32 state;
    s32 frame;
    u8 pad78[0x1000];
} ScriptedScene;

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

extern void draw_camera_facing_sprite(vu0_q, f32, s32, s32, f32, s32, s32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void copy_aligned(void *, const void *, u32);
extern void gs_set_texture_pal(void *, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern Spark D_0022D610[128];
extern ScriptedScene scripted_scene;
extern vu0_q camera_position[];
extern s32 D_002204F8;
extern s32 game_frame_count;
extern struct {
    vu0_q *corners;
    s32 *colors;
    TexCoord *texcoords;
} quad_corners;
extern u8 strip_texcoord_sets[];
extern vu0_q unit_square_corners[];

/* A row of the table of texture corners. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Gives the four corners one color. */
static __inline__ void set_colors(s32 color) {
    quad_corners.colors[0] = color;
    quad_corners.colors[1] = color;
    quad_corners.colors[2] = color;
    quad_corners.colors[3] = color;
}

/* Moves a point by a step and gives it back. */
static __inline__ vu0_q add_to(vu0_q *to, vu0_q step) {
    vu0_q r = *to;

    r = vu0_add_xyz(r, step);
    *to = r;
    return *to;
}

/* Fills the four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* Two sparks of one color at a place, the second one fainter; the routine called is draw_camera_facing_sprite. */
#define PUT_SPARKS(at, color)                                                                                 \
    func_004FCAC8(at, spark->size, color, spark->f34, spark->f2C, 0x31, 2, 0.001f);                         \
    func_004FCAC8(at, spark->second_size, color, spark->f34 >> 1, spark->f2C, 0x31, 2, 0.001f)

/* The four corners of a square of size 2 in front of the camera. */
static __inline__ void set_screen(const vu0_q *axes) {
    vu0_q one = vu0_lit_x(1.0f);
    vu0_q center = vu0_add_xyz(camera_position[0], vu0_scale_xyz(axes[0], one));
    vu0_q corner;

    corner = center;
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], one));
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[2], one));
    quad_corners.corners[0] = corner;
    corner = center;
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[1], one));
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[2], one));
    quad_corners.corners[1] = corner;
    corner = center;
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], one));
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[2], one));
    quad_corners.corners[2] = corner;
    corner = center;
    corner = vu0_sub_xyz(corner, vu0_scale_xyz(axes[1], one));
    corner = vu0_add_xyz(corner, vu0_scale_xyz(axes[2], one));
    quad_corners.corners[3] = corner;
}

/* A corner turned by a matrix. */
static __inline__ void turn_to(vu0_q *to, const vu0_q *v, const vu0_q *m) {
    vu0_q out[1];

    out[0] = vu0_turn4(*v, m);
    *to = out[0];
}

/* The corners of a sheet of size 20 that faces the camera. */
static __inline__ void set_sheet(const vu0_q *position, const vu0_q *axes) {
    vu0_q m[4];
    vu0_q size = vu0_const_x(0x41A00000);
    vu0_q way;
    vu0_q front, side, up, place;
    vu0_q *rows = m;
    s32 i;

    front = axes[0];
    side = vu0_scale_xyz(axes[1], size);
    up = vu0_scale_xyz(axes[2], size);
    way = front;
    vu0_normalize(&way);
    place = vu0_add_xyz(way, *position);
    set_rows(rows, front, side, up, vu0_set_w(place, vu0_w_const(0x3F80)));
    for (i = 0; i < 4; i++) {
        turn_to(&quad_corners.corners[i], &unit_square_corners[i], m);
    }
}

/* Draws the sparks round a moby, a dark sheet over the screen that fades with the time and a coloured glow behind it. */
void owner_sparks_draw(Moby *moby) {
    vu0_q point;
    vu0_q place;
    vu0_q step;
    Spark *sparks = D_0022D610;
    Spark *spark;
    const TexCoord *from;
    s32 i, left, color;
    f32 scroll;
    s32 k;

    for (i = 0; i < 128; i++) {
        spark = &sparks[i];
        if (spark->owner == moby) {
            step = moby->position;
            point = spark->offset;
            place = add_to(&point, step);
            if (scripted_scene.state == 22) {
                PUT_SPARKS(point, 0xFF204020);
            }
            if (scripted_scene.state == 23) {
                PUT_SPARKS(point, 0xFFFF8040);
            }
            if (scripted_scene.state == 24) {
                PUT_SPARKS(point, 0xFF20AAFF);
            }
            if (scripted_scene.state == 25) {
                PUT_SPARKS(place, 0xFFFFFFFF);
            }
        }
    }
    left = __builtin_abs(scripted_scene.frame - 75);
    color = 0x10101;
    if (left < 42) {
        color = color_mix_pal(0x80010101, 0xFF010101, (50.0f - (f32)left) / 42.0f);
    }
    D_002204F8 |= 1;
    set_screen(&camera_position[2]);
    copy_aligned(quad_corners.texcoords, entry(strip_texcoord_sets, 3), 0x20);
    set_colors(color);
    gs_set_texture_pal(&quad_corners, 22);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    draw_buffers_submit_quad_pal(&quad_corners, 1);
    scroll = (f32)(game_frame_count % 60) / 60.0f;
    from = (const TexCoord *)entry(strip_texcoord_sets, 3);
    for (k = 0; k < 4; k++) {
        quad_corners.texcoords[k].u = from[k].u * 10.0f + scroll;
        quad_corners.texcoords[k].v = from[k].v * 10.0f + 0.0f;
    }
    if (scripted_scene.state == 22) {
        set_colors(0x20204020);
    }
    if (scripted_scene.state == 23) {
        set_colors(0x20804020);
    }
    if (scripted_scene.state == 24) {
        set_colors(0x15104080);
    }
    if (scripted_scene.state == 25) {
        set_colors(0x20404040);
    }
    gs_set_texture_pal(&quad_corners, 32);
    gs_set_blend_mode(&quad_corners, 0, 1, 1);
    set_sheet(&moby->position, &camera_position[2]);
    draw_buffers_submit_quad_pal(&quad_corners, 1);
}
