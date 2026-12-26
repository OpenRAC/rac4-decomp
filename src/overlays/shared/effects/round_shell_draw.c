/* cflags: -mvu0-use-vf0-vf7 -ffast-math @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

/* A vector copied as a whole. */
typedef struct {
    vu0_q q;
} Quad;

typedef struct {
    f32 x, y;
} Vec2;

typedef struct {
    s32 flags;
    s32 face_color;
    s32 rim_color;
    f32 face_distortion;
    f32 rim_distortion;
    f32 facing_bias;
    f32 facing_gain;
    s32 noise_id;
    f32 phase_step;
    u8 is_inside;
    u8 pad25[3];
    s32 fade_rows;
    f32 fade_rim_distortion;
    f32 fade_face_distortion;
    s32 fade_face_color;
    s32 fade_rim_color;
} ShellParams;

/* Pointers to the vertex arrays. */
typedef struct {
    vu0_q *points;
    u32 *colors;
} Quads;

typedef struct {
    Vec2 *texcoords;
    void *normals;
} Coords;

s32 round_shell_texture_id = -1;
extern Quads quad_draw_context_full;
extern Coords D_00222258;
extern vu0_q camera_position_l00_menu[];
extern s32 D_00223120;

extern s32 color_mix(s32, s32, f32);
extern f32 lerp_float(f32, f32, f32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);
extern void view_project_point_to_screen(vu0_q, Vec2 *);
extern void view_project_points(void *, void *, s32);
extern f32 vector_angle_between(s32 *, vu0_q, vu0_q, s32);
extern f32 cyclic_curve_sample_table(s32 *, s32, f32);

/* The dot product of a and b in x; saved keeps it. */
static __inline__ vu0_q dot_xyz(vu0_q a, vu0_q b, vu0_q *saved) {
    vu0_q product = vu0_mul(a, b);
    vu0_q sum = vu0_sum_lo_xyz(product, vu0_ones());
    saved[0] = sum;
    return sum;
}

/* v times scale. */
static __inline__ vu0_q scaled(vu0_q v, f32 scale) {
    return vu0_scale_xyz(v, vu0_float_x(scale));
}

/* The length of v; saved keeps its square and the length. */
static __inline__ f32 length_xyz(vu0_q v, vu0_q *saved) {
    vu0_q sum = vu0_sum_lo_xyz(vu0_square(v), vu0_ones());
    vu0_q root = vu0_sqrt_slot_x(sum, &saved[0]);
    saved[1] = root;
    return vu0_read_x(root);
}

/* v at length 1 to *dst. */
static __inline__ void unit_to(vu0_q *dst, vu0_q *saved, vu0_q v) {
    s32 acc;
    vu0_q *unit = dst;

    *dst = v;
    v = vu0_sum_acc(vu0_mul(*unit, *unit), vu0_ones(), acc);
    vu0_normalize_sum_in(unit, saved, v);
}

static __inline__ vu0_q quat_from(vu0_q axis, vu0_q sc, vu0_q zero) {
    return vu0_sub_y_w(vu0_scale_xyz(axis, sc), zero, sc);
}

/* Quaternion of a turn of 2 * half radians about a unit axis. */
#define axis_quat(axis, half, vf15) quat_from(axis, vu0_c60_apart(half, vf15), vu0_clear())

/* A quadword from its two halves. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Draws a round shell around a matrix as rows of quad strips, coloring and distorting each
   vertex by the angle between its normal and the view direction; the last rows fade toward a
   second set of values and the time argument animates the distortion. */
void round_shell_draw(void *unused, vu0_q *transform, ShellParams *params, s32 row_count, f32 time) {
    s32 lo[2] __attribute__((aligned(16)));
    s32 hi[2] __attribute__((aligned(16)));
    vu0_q m0[3];
    vu0_q m1[3];
    vu0_q m2[3];
    vu0_q saved[2];
    vu0_q axis0;
    vu0_q axis1;
    vu0_q axis2;
    vu0_q axis3;
    vu0_q axis4;
    vu0_q axis5;
    vu0_q axis6;
    s32 inside;
    s32 vertex_count;
    s32 pole_row;
    s32 fade_start_row;
    s32 noise_id;
    s32 rim_color;
    s32 face_color;
    s32 rim_rgb;
    s32 turn;
    vu0_q dir;
    Vec2 *texcoords;
    vu0_q *normals;
    vu0_q pos;
    s32 vf15;
    s32 acc;
    vu0_q q;
    vu0_q perp;
    vu0_q v;
    vu0_q d;
    vu0_q nd;
    s32 fade_rows;
    s32 side;
    s32 color;
    s32 i;
    s32 k;
    s32 first;
    s32 last;
    f32 rim_distortion;
    f32 face_distortion;
    f32 noise_phase;
    f32 angle_step;
    f32 phase_step;
    f32 facing_bias;
    f32 facing_gain;
    f32 fade_rate;
    f32 distance;
    f32 facing;
    f32 blend;
    f32 fade_amount;
    f32 distortion;
    f32 size;

    if (params->flags & 1) {
        return;
    }
    if (params->flags / 2 + 1 < row_count) {
        fade_start_row = row_count - params->fade_rows;
        fade_rows = params->fade_rows;
        row_count = params->flags / 2 + 1;
    } else if (row_count == 0) {
        row_count = params->flags / 2 + 1;
        fade_start_row = row_count - params->fade_rows;
        fade_rows = params->fade_rows;
    } else {
        fade_start_row = row_count - params->fade_rows;
        fade_rows = params->fade_rows;
    }
    inside = params->is_inside;
    pole_row = params->flags / 2;
    vertex_count = (params->flags + 1) * 2;
    if (!(vertex_count < 0x97)) {
        return;
    }
    normals = (vu0_q *)D_00222258.normals;
    rim_color = params->rim_color;
    face_color = params->face_color;
    texcoords = (Vec2 *)((u8 *)normals + ((params->flags + 1) << 5));
    rim_rgb = rim_color & 0xFFFFFF;
    rim_distortion = params->rim_distortion;
    face_distortion = params->face_distortion;
    if (fade_rows != 0) {
        fade_rate = 1.0f / (f32)fade_rows;
        if (fade_start_row <= 0) {
            fade_amount = (f32)(-fade_start_row + 1) * fade_rate;

            rim_color = color_mix(rim_color, params->fade_rim_color, fade_amount);
            rim_rgb = rim_color & 0xFFFFFF;
            face_color = color_mix(params->face_color, params->fade_face_color, fade_amount);
            rim_distortion = lerp_float(params->rim_distortion, params->fade_rim_distortion, fade_amount);
            face_distortion = lerp_float(params->face_distortion, params->fade_face_distortion, fade_amount);
        }
    } else {
        fade_rate = 0.0f;
    }
    angle_step = 6.2831853f / (f32)params->flags;
    noise_phase = time - (f32)(s32)time;
    time = noise_phase;
    facing_bias = params->facing_bias;
    facing_gain = params->facing_gain;
    noise_id = params->noise_id;
    phase_step = params->phase_step;
    unit_to(&axis0, saved, transform[2]);
    q = axis_quat(axis0, angle_step * 0.5f, vf15);
    vu0_quat_rows_held(m0, q, acc);
    axis1 = transform[1];
    vu0_normalize_sum_in(&axis1, saved, vu0_sum_acc(vu0_mul(axis1, axis1), vu0_ones(), acc));
    q = axis_quat(axis1, angle_step * 0.5f, vf15);
    vu0_quat_rows_held(m1, q, acc);
    if (inside != 0) {
        d = vu0_sub_xyz(transform[3], camera_position_l00_menu[0]);
    } else {
        d = vu0_sub_xyz(camera_position_l00_menu[0], transform[3]);
    }
    axis2 = transform[2];
    vu0_normalize_sum_in(&axis2, saved, vu0_sum_acc(vu0_mul(axis2, axis2), vu0_ones(), acc));
    v = dot_xyz(d, axis2, saved);
    perp = vu0_sub_xyz(d, vu0_scale_xyz(axis2, v));
    size = vector_angle_between(&D_00223120, transform[0], perp, 0);
    v = dot_xyz(perp, transform[1], saved);
    if (vu0_read_x(v) < 0.0f) {
        size = -size;
    }
    turn = (s32)(size / angle_step);
    size = (f32)turn * angle_step;
    unit_to(&axis3, saved, transform[2]);
    dir = join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3F800000, 0));
    q = axis_quat(axis3, size * 0.5f, vf15);
    vu0_quat_rows_held(m2, q, acc);
    saved[0] = vu0_turn4_row(dir, transform[0], transform[1], transform[2], transform[3], acc);
    dir = saved[0];
    gs_set_blend_mode(&quad_draw_context_full, 2, 2, 1);
    pos = dir;
    gs_set_texture(&quad_draw_context_full, round_shell_texture_id);
    pos = vu0_add_xyz(pos, transform[3]);
    view_project_point_to_screen(pos, texcoords);
    unit_to(&axis4, saved, dir);
    d = vu0_sub_xyz(pos, camera_position_l00_menu[0]);
    v = axis4;
    distance = length_xyz(d, saved);
    d = scaled(d, 1.0f / distance);
    v = dot_xyz(v, d, saved);
    facing = vu0_read_x(v);
    if (facing > 0.0f ? (inside ^ 1) != 0 : inside != 0) {
        facing = fabs_asm(facing);
        blend = (facing - facing_bias) * facing_gain;
        blend = blend < 1.0f ? blend : 1.0f;
        blend = blend > 0.0f ? blend : 0.0f;
        color = color_mix(rim_color, face_color, blend);
        distortion = lerp_float(rim_distortion, face_distortion, blend);
        distortion *= 1.0f / (distance + 1.0f);
        texcoords->x += distortion * cyclic_curve_sample_table(&D_00223120, noise_id, noise_phase);
        texcoords->y += distortion * cyclic_curve_sample_table(&D_00223120, noise_id, -noise_phase);
        lo[0] = 0;
        hi[0] = vertex_count;
    } else {
        hi[0] = -1;
        lo[0] = vertex_count;
        color = rim_rgb;
    }
    for (k = 0; k < vertex_count; k += 2) {
        ((Quad *)quad_draw_context_full.points)[k] = *(Quad *)&pos;
        quad_draw_context_full.colors[k] = color;
        D_00222258.texcoords[k] = *texcoords;
    }

    for (i = 0, side = 0; i < row_count; i++) {
        s32 wrap;

        side ^= 1;
        dir = vu0_turn4_row(dir, m1[0], m1[1], m1[2], vu0_unit_r(), acc);
        lo[side] = vertex_count;
        hi[side] = -1;
        noise_phase = time + (f32)(params->flags * i + i + turn) * phase_step;
        if (!(i < fade_start_row)) {
            fade_amount = (f32)(i - fade_start_row + 1) * fade_rate;

            rim_color = color_mix(params->rim_color, params->fade_rim_color, fade_amount);
            face_color = color_mix(params->face_color, params->fade_face_color, fade_amount);
            rim_rgb = rim_color & 0xFFFFFF;
            rim_distortion = lerp_float(params->rim_distortion, params->fade_rim_distortion, fade_amount);
            face_distortion = lerp_float(params->face_distortion, params->fade_face_distortion, fade_amount);
        }
        if (i == pole_row) {
            break;
        }
        q = vu0_turn4_row(dir, m2[0], m2[1], m2[2], vu0_unit_r(), acc);
        for (k = side; k < vertex_count; k += 2) {
            vu0_q *normal = &normals[k];

            unit_to(&axis5, saved, q);
            *normal = axis5;
            quad_draw_context_full.points[k] = vu0_add_xyz(q, transform[3]);
            q = vu0_turn_self(q, m0);
        }
        view_project_points(quad_draw_context_full.points, texcoords, vertex_count);
        for (k = side; k < vertex_count - 2; k += 2) {
            d = vu0_sub_xyz(quad_draw_context_full.points[k], camera_position_l00_menu[0]);
            distance = length_xyz(d, saved);
            nd = scaled(d, 1.0f / distance);
            v = dot_xyz(normals[k], nd, saved);
            facing = vu0_read_x(v);
            if (facing > 0.0f ? (inside ^ 1) != 0 : inside != 0) {
                facing = fabs_asm(facing);
                blend = (facing - facing_bias) * facing_gain;
                blend = blend < 1.0f ? blend : 1.0f;
                blend = blend > 0.0f ? blend : 0.0f;
                quad_draw_context_full.colors[k] = color_mix(rim_color, face_color, blend);
                distortion = lerp_float(rim_distortion, face_distortion, blend);
                distortion *= 1.0f / (distance + 1.0f);
                D_00222258.texcoords[k].x = texcoords[k].x + distortion * cyclic_curve_sample_table(&D_00223120, noise_id, noise_phase);
                D_00222258.texcoords[k].y = texcoords[k].y + distortion * cyclic_curve_sample_table(&D_00223120, noise_id, -noise_phase);
                lo[side] = k < lo[side] ? k : lo[side];
                hi[side] = hi[side] < k ? k : hi[side];
            } else {
                quad_draw_context_full.colors[k] = rim_rgb;
                D_00222258.texcoords[k] = texcoords[k];
            }
            noise_phase += phase_step;
        }
        wrap = lo[side];
        if (wrap == side) {
            quad_draw_context_full.points[k] = quad_draw_context_full.points[side];
            quad_draw_context_full.colors[k] = quad_draw_context_full.colors[side];
            D_00222258.texcoords[k] = D_00222258.texcoords[side];
            hi[side] = hi[side] < k ? k : hi[side];
        }
        first = lo[1] < lo[0] ? lo[1] : lo[0];
        last = hi[0] < hi[1] ? hi[1] : hi[0];
        if (!(last < first)) {
            s32 end = last + 2;

            first -= 2;
            first = -1 < first ? first : 0;
            if (!(end < vertex_count - 1)) end = vertex_count - 1;
            draw_arrays_submit(&quad_draw_context_full, end - first + 1, &quad_draw_context_full.points[first], &quad_draw_context_full.colors[first], &D_00222258.texcoords[first], 1, 1);
        }
    }
    if (i != pole_row) {
        return;
    }
    if (!(i < row_count)) {
        return;
    }
    side ^= 1;
    noise_phase = time + (f32)(params->flags * i + i) * phase_step;
    if (!(i < fade_start_row)) {
        fade_amount = (f32)(i - fade_start_row + 1) * fade_rate;

        rim_color = color_mix(params->rim_color, params->fade_rim_color, fade_amount);
        face_color = color_mix(params->face_color, params->fade_face_color, fade_amount);
        rim_rgb = rim_color & 0xFFFFFF;
        rim_distortion = lerp_float(params->rim_distortion, params->fade_rim_distortion, fade_amount);
        face_distortion = lerp_float(params->face_distortion, params->fade_face_distortion, fade_amount);
    }
    dir = vu0_turn4_row(dir, m1[0], m1[1], m1[2], vu0_unit_r(), acc);
    {
    vu0_q pos2;
    pos2 = dir;
    pos2 = vu0_add_xyz(pos2, transform[3]);
    view_project_point_to_screen(pos2, texcoords);
    unit_to(&axis6, saved, dir);
    d = vu0_sub_xyz(pos2, camera_position_l00_menu[0]);
    v = axis6;
    distance = length_xyz(d, saved);
    d = scaled(d, 1.0f / distance);
    v = dot_xyz(v, d, saved);
    facing = vu0_read_x(v);
    if (facing > 0.0f ? (inside ^ 1) != 0 : inside != 0) {
        facing = fabs_asm(facing);
        blend = (facing - facing_bias) * facing_gain;
        blend = blend < 1.0f ? blend : 1.0f;
        blend = blend > 0.0f ? blend : 0.0f;
        color = color_mix(rim_color, face_color, blend);
        distortion = lerp_float(rim_distortion, face_distortion, blend);
        distortion *= 1.0f / (distance + 1.0f);
        texcoords->x += distortion * cyclic_curve_sample_table(&D_00223120, noise_id, noise_phase);
        texcoords->y += distortion * cyclic_curve_sample_table(&D_00223120, noise_id, -noise_phase);
        lo[side] = side;
        hi[side] = ~side & vertex_count;
    } else {
        hi[0] = -1;
        lo[0] = vertex_count;
        color = rim_rgb;
    }
    for (k = side; k < vertex_count; k += 2) {
        ((Quad *)quad_draw_context_full.points)[k] = *(Quad *)&pos2;
        quad_draw_context_full.colors[k] = color;
        D_00222258.texcoords[k] = *texcoords;
    }
    }
    first = lo[1] < lo[0] ? lo[1] : lo[0];
    last = hi[0] < hi[1] ? hi[1] : hi[0];
    if (!(last < first)) {
        s32 end = last + 2;

        first -= 2;
        first = -1 < first ? first : 0;
        if (!(end < vertex_count - 1)) end = vertex_count - 1;
        draw_arrays_submit(&quad_draw_context_full, end - first + 1, &quad_draw_context_full.points[first], &quad_draw_context_full.colors[first], &D_00222258.texcoords[first], 1, 1);
    }
}
