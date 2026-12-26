/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

/* The state of a burst: how long it lasts and what it draws. */
typedef struct {
    f32 refraction_start_size;
    f32 refraction_end_size;
    f32 f8;
    f32 ring_size;
    s16 frames_left;
    s16 duration_frames;
    s16 f14;
    s16 f16;
    s16 has_refraction;
    s16 has_screen_flash;
    u8 pad1C[2];
    s16 f1E;
    u8 pad20[0x3C - 0x20];
    s16 f3C;
    u8 pad3E[0x60 - 0x3E];
    s32 color;
    u8 pad64[0x80 - 0x64];
    vu0_q ring_axes[2];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *pvars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

typedef struct {
    vu0_q f0;
    u8 pad10[0x460];
} Slot;

typedef struct {
    u8 pad0[0x150];
    s16 f150;
    s16 f152;
} Screen;

extern s32 current_view;
extern Screen display_settings;
extern vu0_q *quad_corners;
extern struct {
    s32 *colors;
    f32 (*texcoords)[2];
} quad_colors;
extern vu0_q camera_position;
extern Slot D_00230550[];
extern vu0_q unit_square_corners[];
extern u8 strip_texcoord_sets[];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit_quad_pal(void *, s32);
extern void gs_set_register_cached_pal(void *, s32, u64, s32);
extern void draw_screen_rect_pal(s32, s32, s32, s32, u64);
extern f32 angle_add_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern void copy_aligned(void *, const void *, u32);
extern s32 color_mix_pal(s32, s32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void refraction_quad_draw(vu0_q *, s32, f32, f32, f32, f32, f32, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* A part of a whole. */
static __inline__ f32 part_of(f32 x, f32 whole) {
    return x / whole;
}

/* Three axes with the first along a direction; the second is square to it and to another one. */
static __inline__ void axes_from(vu0_q *axes, vu0_q front, vu0_q up) {
    s32 acc;

    axes[0] = front;
    axes[1] = vu0_cross_acc(front, up, front, acc);
    axes[2] = vu0_cross_acc(axes[1], front, axes[1], acc);
}

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    s32 vf15;
    vu0_q lanes = vu0_c60_apart(half, vf15);

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), vu0_clear(), lanes);
}

/* Two halves of a vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* A number in memory. */
static __inline__ f32 number_at(const f32 *at) {
    return *at;
}

/* A row turned by a unit quaternion. */
#define TURN(v, quat, acc) \
    vu0_spin_acc(v, vu0_scale(quat, vu0_root2_x()), acc)

/* Gives the four corners one colour. */
static __inline__ void set_colors(s32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* Draws a square that stands across an axis, turned about it by an angle. */
static __inline__ void draw_ring(const vu0_q *at, const vu0_q *direction, f32 size, f32 angle) {
    vu0_q up[1];
    vu0_q m[4];
    vu0_q quat, scale, x, y, z;
    vu0_q axis;
    s32 i, acc;

    up[0] = vu0_rotated_axis();
    axis = *direction;
    quat = axis_quat(axis, angle * 0.5f);
    if (fabs_asm(vec_z(axis)) < 0.9f) {
        axes_from(m, axis, up[0]);
    } else {
        axes_from(m, axis, join(vu0_xy_const(0xBF800000, 0), vu0_z_const(0)));
    }
    scale = vu0_float_x(size);
    m[1] = vu0_scale_xyz(m[1], scale);
    m[2] = vu0_scale_xyz(m[2], scale);
    x = m[0];
    x = TURN(x, quat, acc);
    y = m[1];
    y = TURN(y, quat, acc);
    z = m[2];
    z = TURN(z, quat, acc);
    m[3] = vu0_set_w(*at, vu0_w_const(0x3F80));
    m[0] = x;
    m[1] = y;
    m[2] = z;
    for (i = 0; i < 4; i++) {
        vu0_q *out = quad_corners;

        up[0] = vu0_turn4(unit_square_corners[i], m);
        out[i] = up[0];
    }
}

/* Cross product of a and b with the caller's ACC variable; w comes from b. */
static __inline__ vu0_q cross(const vu0_q *a, const vu0_q *b, s32 *acc) {
    return vu0_cross_acc(*b, *a, *b, *acc);
}

/* The four rows of a matrix. */
static __inline__ void set_rows(vu0_q *m, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    m[0] = x;
    m[1] = y;
    m[2] = z;
    m[3] = w;
}

/* Makes the matrix of a sprite that faces the camera: axes and centre. line goes from the point to the camera, row is a
 * row of the camera's matrix. */
static __inline__ void face(vu0_q line, vu0_q row, const vu0_q *at, f32 size, f32 depth, vu0_q *m) {
    vu0_q view, side, up, right, high, base;
    s32 acc;

    view = line;
    side = cross(&row, &view, &acc);
    up = cross(&view, &side, &acc);
    right = vu0_resize_at_acc2(&side, size, &acc);
    high = vu0_resize_at_acc2(&up, size, &acc);
    base = vu0_resize_at_acc2(&line, depth, &acc);
    base = vu0_add_xyz(base, *at);
    base = vu0_set_w(base, vu0_w_const(0x3F80));
    set_rows(m, view, right, high, base);
}

/* A corner of a square. */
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

/* Draws a square that faces the camera at a point. */
static __inline__ void draw_glow(const vu0_q *at, f32 size, f32 depth) {
    vu0_q m[4];
    vu0_q eye, row;
    s32 i;

    eye = vu0_sub_xyz(camera_position, *at);
    row = D_00230550[current_view].f0;
    face(eye, row, at, size, depth, m);
    for (i = 0; i < 4; i++) {
        const vu0_q *row = m;

        turn(&quad_corners[i], corner(i), row[0], row);
    }
}

/* Draws one of the two rings of a burst: it grows, turns and fades out in the last third of its time. */
static __inline__ void draw_wave(Moby *moby, Vars *vars, s32 index) {
    f32 time = part_of(50 - vars->frames_left, 17.0f);

    time = time > 1.0f ? 1.0f : time;
    time = time < 0.0f ? 0.0f : time;

    if (time > 0.0f && time < 1.0f) {
        f32 size, angle;
        f32 bright = 1.0f;
        vu0_q at;

        at = vu0_add_xyz(moby->position, vu0_scale_xyz(vars->ring_axes[0], vu0_const_x(0x3E19999A)));
        size = lerp_float_pal(0.0f, number_at(&vars->ring_size) * 4.5f, time);
        if (time > 0.66f) {
            f32 rest = 0.34f; bright -= (time - 0.66f) / rest;
        }
        bright = bright > 1.0f ? 1.0f : bright;
        bright = bright < 0.0f ? 0.0f : bright;
        if (moby->yaw > 0.0f) {
            angle = angle_add_pal(moby->yaw, lerp_float_pal(0.0f, 4.712389f, time));
        } else {
            angle = angle_sub_pal(moby->yaw, lerp_float_pal(0.0f, 3.1415927f, time));
        }
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        gs_set_texture_pal(&quad_corners, 0x59);
        set_colors(color_mix_pal(vars->color & 0xFFFFFF, vars->color, bright));
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        draw_ring(&at, &vars->ring_axes[index], size, angle);
        draw_buffers_submit_quad_pal(&quad_corners, 1);
    }
}

/* Draws what a burst shows: a flash of the whole screen in its first frames, a picture that bends what is behind it, two
 * rings and a small glow. */
void explosion_flash_draw(Moby *moby) {
    Vars *vars = moby->pvars;

    if (vars->has_screen_flash && vars->duration_frames - vars->frames_left < 2 && vars->f14) {
        gs_set_register_cached_pal(&quad_corners, 0x42, 0x48, 0);
        draw_screen_rect_pal(0, display_settings.f152, 0, display_settings.f150, (s32)0x80808080);
    }
    if (vars->has_refraction) {
        if (vars->duration_frames - vars->frames_left < 10) {
            refraction_quad_draw(&moby->position, 0x3B, vars->refraction_start_size + (vars->refraction_end_size - vars->refraction_start_size) * part_of(vars->duration_frames - vars->frames_left, 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if (vars->frames_left >= 46 && vars->frames_left < 50) {
            refraction_quad_draw(&moby->position, 0x3B, vars->refraction_start_size + (vars->refraction_end_size - vars->refraction_start_size) * part_of(vars->frames_left - 45, 10.0f), 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (vars->f16) {
        draw_wave(moby, vars, 0);
    }
    if (vars->f3C) {
        draw_wave(moby, vars, 1);
    }
    if (vars->f1E && vars->f14) {
        f32 bright = vars->f14 * vars->f8;
        vu0_q way, offset, near;

        gs_set_blend_mode(&quad_corners, 6, 1, 1);
        gs_set_texture_pal(&quad_corners, 0xB);
        copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 3), 0x20);
        set_colors(color_mix_pal(0xFFFFFF, -1, bright));
        way = vu0_sub_xyz(moby->position, camera_position);
        offset = vu0_resize_copy(way, 0.1f);
        near = vu0_add_xyz(camera_position, offset);
        draw_glow(&near, 0.075f, 0.0f);
        draw_buffers_submit_quad_pal(&quad_corners, 1);
    }
}
