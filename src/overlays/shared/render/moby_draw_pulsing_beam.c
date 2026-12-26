/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* What the object keeps for itself. */
typedef struct {
    u8 pad000[0x5A0];
    vu0_q place;
    u8 pad5B0[0x614 - 0x5B0];
    u8 alpha;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    f32 x, y;
} TexCoord;

extern vu0_q *quad_corners;
extern struct {
    u32 *colors;
    TexCoord *texcoords;
} quad_colors;
extern s32 game_frame_count;
extern vu0_q camera_position;
extern vu0_q camera_basis[];
extern u8 *particle_texture_table[];
extern vu0_q unit_square_corners[];
extern u8 strip_texcoord_sets[];
extern s32 D_002239D0[2];

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit_quad(void *, s32);
extern void copy_aligned(void *, const void *, u32);
extern f32 math_sin(f32);
extern f32 angle_add(f32, f32);
extern u32 color_mix(u32, u32, f32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 lerp_float(f32, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Texture coordinates at an offset in the table. */
static __inline__ const TexCoord *entry(const u8 *table, u32 offset) {
    return (const TexCoord *)(table + offset);
}

/* The quaternion of a turn around a unit axis, from half the angle. */
static __inline__ vu0_q axis_quat(vu0_q axis, f32 half) {
    vu0_q vf15;
    vu0_q lanes = vu0_c60_apart_vf(half, vf15);
    vu0_q clear = vu0_clear();

    return vu0_sub_y_w(vu0_axis_xyz(axis, lanes), clear, lanes);
}

/* The camera's axes turned about the first one, scaled, and put a little in front of a point. */
static __inline__ void face(vu0_q *out, const vu0_q *position, f32 angle, f32 size) {
    vu0_q quat = axis_quat(camera_basis[0], angle);
    vu0_q x, y, z;
    s32 acc;

    x = vu0_spin_acc(camera_basis[0], vu0_scale(quat, vu0_root2_x()), acc);
    y = vu0_spin_acc(camera_basis[1], vu0_scale(quat, vu0_root2_x()), acc);
    z = vu0_spin_acc(camera_basis[2], vu0_scale(quat, vu0_root2_x()), acc);
    y = vu0_scale_xyz(y, vu0_float_x(size));
    z = vu0_scale_xyz(z, vu0_float_x(size));
    out[3] = vu0_set_w(vu0_add_xyz(vu0_resize_acc(x, -0.1f, acc), *position), vu0_w_bits(0x3F800000));
    out[1] = y;
    out[2] = z;
    out[0] = x;
}

/* Corner i of the square. */
static __inline__ vu0_q corner(s32 i) {
    return unit_square_corners[i];
}

/* Corner i of the square, from v through a matrix. */
static __inline__ void put(s32 i, vu0_q v, vu0_q first, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(v, first, m[1], m[2], m[3], acc);
    quad_corners[i] = r[0];
}

/* Draws the glow at a point. */
static __inline__ void draw_glow(const vu0_q *position, f32 angle, f32 size) {
    vu0_q m[4];
    s32 i;

    face(m, position, angle, size);
    for (i = 0; i < 4; i++) {
        const vu0_q *p = m;

        put(i, corner(i), m[0], p);
    }
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* One color for all four corners. */
static __inline__ void set_colors(u32 color) {
    quad_colors.colors[0] = color;
    quad_colors.colors[1] = color;
    quad_colors.colors[2] = color;
    quad_colors.colors[3] = color;
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a strip along a line that faces the camera. */
static __inline__ void draw_line(const vu0_q *from, const vu0_q *to, f32 width) {
    f32 height = 0.0f;
    vu0_q saved[2];
    vu0_q eye, along;
    vu0_q t, lift, side, near_side, far_side;

    eye = vu0_sub_xyz(camera_position, *from);
    along = vu0_sub_xyz(*to, *from);
    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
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
    set_colors(0xCF40FF40);
    draw_buffers_submit_quad(&quad_corners, 1);
}

/* Draws a pulsing beam from a point at pvar 0x5A0 to the moby's first joint, spawning sparks
   along it; while the alpha byte is 0 it also draws a glow at that point. */
void moby_draw_pulsing_beam(Moby *moby) {
    vu0_q joint_position, from, at, start, speed, step_direction;
    vu0_q v; /* the distance, then the start point */
    Vars *pvars = moby->vars;
    f32 length, distance_left, fade, phase, angle, pulse, size;
    u32 color;
    s32 i;

    moby_joint_world_position(moby, 0, &joint_position);
    {
        vu0_q saved[2];

        vu0_sqrt_onto(v, vu0_sum_own_ones(vu0_square(vu0_sub_xyz(joint_position, pvars->place))), saved);
    }
    length = vu0_read_x(v);
    distance_left = length;
    step_direction = pvars->place;
    v = joint_position; step_direction = vu0_scale_xyz(vu0_sub_xyz(step_direction, v), vu0_float_x(0.5f / distance_left));
    if (pvars->alpha) {
        fade = (f32)pvars->alpha / 255.0f;
    } else {
        fade = 1.0f;
    }
    phase = (f32)(game_frame_count % 15) / 15.0f;
    phase += phase;
    angle = phase * 3.1415927f - 3.1415927f;
    at = joint_position;
    pulse = math_sin(angle) * 0.5f + 0.5f;
    color = color_mix(0xCF40FF40, 0xCF40FF40, pulse);
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 0x47);
    set_colors(color_mix(color, 0xAF408040, 0.66f));
    copy_aligned(quad_colors.texcoords, entry(strip_texcoord_sets, 0x60), 0x20);
    size = lerp_float(0.6f, 0.9f, pulse) * fade;
    if (pvars->alpha == 0) {
        draw_glow(&pvars->place, angle * 0.5f, size);
    }
    if (pvars->alpha == 0) {
        const TexCoord *uv;

        gs_set_texture(&quad_corners, 0x45);
        gs_set_blend_mode(&quad_corners, 1, 1, 1);
        uv = entry(strip_texcoord_sets, 0x60);
        for (i = 0; i < 4; i++) {
            quad_colors.texcoords[i].x = uv[i].x + pulse;
            quad_colors.texcoords[i].y = uv[i].y + 0.0f;
        }
        while (distance_left > 0.0f) {
            from = at;
            at = vu0_add_xyz(at, vu0_scale_xyz(step_direction, vu0_float_x(0.5f <= distance_left ? 1.0f : distance_left * 2.0f)));
            angle = angle_add(angle, 0.5f <= distance_left ? -0.3f : distance_left * 2.0f * -0.3f);
            math_sin(angle);
            draw_line(&from, &at, 0.12f);
            distance_left -= 0.5f;
            if (rand_range(0.0f, 1.0f) > 0.85f) {
                s32 life = rand_int(8, 16);
                f32 yaw = rand_angle();
                f32 pitch = rand_angle();
                vu0_q offset = vector_from_angles(D_002239D0, 0.1f, yaw, pitch);
                u8 *spark;

                start = vu0_add_xyz(vector_lerp(from, at, rand_range(0.0f, 1.0f)), offset);
                speed = vu0_scale_xyz(step_direction, vu0_lit_x(0.41666669f));
                spark = particle_type_61_spawn(&start, &speed, life, 0x308020, 0, 0x40, 0, 42000.0f, 84000.0f, 0.0f, 6);
                if (spark) {
                    spark[3] = rand_below(2) ? 0x48 : 0x44;
                    spark[2] = *particle_texture_table[0x69];
                }
            }
        }
    }
}
