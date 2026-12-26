/* cflags: @divpad -G16 -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 time;
    s32 source;
    s32 kind;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Moby;

typedef struct {
    u32 u;
    u32 v;
} Offset;

typedef struct {
    vu0_q rows[4];
    u8 pad40[0x470 - 0x40];
} View;

s32 shot_light_flash_key_times[4] = {0, 2, 5, 8};
f32 shot_light_flash_key_sizes[4] = {1.0f, 1.5f, 0.5f, 0.2f};
s32 shot_light_flash_key_alphas[4] = {0x80, 0xC0, 0x80, 0};
f32 shot_light_flash_key_whiteness[4] = {0.3f, 0.4f, 0.2f, 0.0f};
extern Offset shot_light_flash_spin_center[];
extern s32 current_view;
extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    void *texcoords;
} quad_colors;
extern vu0_q camera_position[4];
extern View D_00230550[4];
extern vu0_q unit_square_corners[];
extern u8 strip_texcoord_sets[];
extern s32 missile_colors_full[];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern s32 color_mix_pal(s32, s32, f32);
extern f32 rand_angle_pal(void);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void points_rotate_about_center(void *, u64, s32, void *, f32);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Both words of an offset in one register. */
static __inline__ u64 offset_words(Offset offset) {
    return ((u64)offset.v << 32) | offset.u;
}

/* Turns the texture of a sheet about a point. */
static __inline__ void spin(void *sheet, Offset offset, f32 angle) {
    points_rotate_about_center(sheet, offset_words(offset), 4, quad_colors.texcoords, angle);
}

/* The four corners of a sheet in one colour. */
static __inline__ void paint(s32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* A corner of a sheet of one by one. */
static __inline__ vu0_q corner(s32 index) {
    return unit_square_corners[index];
}

/* A corner turned by the four rows of a sheet. */
static __inline__ void turn(vu0_q *out, vu0_q v, vu0_q first, const vu0_q *rows) {
    vu0_q turned[1];
    s32 acc;

    turned[0] = vu0_turn4_row(v, first, rows[1], rows[2], rows[3], acc);
    *out = turned[0];
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* A vector made one long. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* v less d. */
static __inline__ void take_from(vu0_q *v, vu0_q d) {
    *v = vu0_sub_xyz(*v, d);
}

/* a less b. */
static __inline__ vu0_q minus(vu0_q a, vu0_q b) {
    take_from(&a, b);
    return a;
}

/* Makes the way to the camera the front axis of a sheet. Returns its side axis, across the camera's row up. */
static __inline__ vu0_q start_axes(vu0_q *front, const vu0_q *way, vu0_q up) {
    s32 acc;

    *front = *way;
    return vu0_cross_acc(*front, up, *front, acc);
}

/* Puts the four corners of a sheet that faces the camera, one unit in front of a point. */
static __inline__ void face_camera(const vu0_q *at, f32 width, f32 height) {
    vu0_q m[4];
    vu0_q *rows = m;
    vu0_q way, front, side, top, place;
    s32 i, acc;

    way = minus(camera_position[0], *at);
    side = start_axes(&front, &way, D_00230550[current_view].rows[0]);
    top = vu0_cross_acc(side, front, side, acc);
    side = vu0_resize_at_acc(&side, width, &acc);
    top = vu0_resize_at_acc(&top, height, &acc);
    place = vu0_set_w(vu0_add_xyz(unit(way), *at), vu0_w_bits(0x3F800000));
    set_rows(rows, front, side, top, place);
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        turn(&quad_corners[i], corner(i), row[0], row);
    }
}

/* Draws the light of a shot: a small sheet that fades in and, for its first frames, a flash that grows, changes its colour
 * and turns at random. */
void shot_light_draw(Moby *moby) {
    Vars *vars = moby->vars;
    s32 color = missile_colors_full[vars->kind];
    f32 fraction;

    gs_set_blend_mode(&quad_corners, 0, 2, 1);
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
    if (vars->source) {
        fraction = vars->time / 42.0f;
    } else {
        fraction = vars->time / 17.0f;
    }
    {
        s32 tint = color_mix_pal(color | 0x80000000, color, fraction);

        gs_set_texture_pal(&quad_corners, 11);
        paint(tint);
        face_camera(&moby->position, 0.4f, 0.6f);
        draw_buffers_submit_quad_pal(&quad_corners, 1);
    }
    if (vars->time < shot_light_flash_key_times[3]) {
        Offset offset = shot_light_flash_spin_center[0];
        s32 next, last, alpha, tint;
        f32 size, width, height;

        for (next = 1; next < 4; next++) {
            if (vars->time < shot_light_flash_key_times[next]) {
                break;
            }
        }
        last = next - 1;
        fraction = (f32)(vars->time - shot_light_flash_key_times[last]) / (f32)(shot_light_flash_key_times[next] - shot_light_flash_key_times[last]);
        size = lerp_float_pal(shot_light_flash_key_sizes[last], shot_light_flash_key_sizes[next], fraction);
        height = size * 1.2f;
        width = size * 0.9f;
        alpha = lerp_int(shot_light_flash_key_alphas[last], shot_light_flash_key_alphas[next], fraction);
        tint = color_mix_pal(color, 0xC0C0C0, lerp_float_pal(shot_light_flash_key_whiteness[last], shot_light_flash_key_whiteness[next], fraction)) | (alpha << 24);
        gs_set_texture_pal(&quad_corners, 0x31);
        paint(tint);
        face_camera(&moby->position, width, height);
        spin(&quad_corners, offset, rand_angle_pal());
        draw_buffers_submit_quad_pal(&quad_corners, 1);
    }
}
