/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[8];
    s64 tag[4];
} Quad;

typedef struct {
    u8 p0[0x270];
    vu0_q direction;
} Target;

typedef struct {
    u8 p0[8];
    u32 color;
    u8 pC[0x30 - 0xC];
    vu0_q position;
    Target *f40;
} ShieldVars;

typedef struct {
    u8 p0[0xAC];
    ShieldVars *vars;
} Obj;

typedef struct { f32 x, y, z; } Point;
typedef struct { f32 s, t; } Uv;
typedef struct { vu0_q f0; u8 p10[0x470 - 0x10]; } Camera;

extern s32 current_view;
extern Camera view_cameras[];
extern u8 quad_corners[4];
s32 shield_shell_texture = 0x15;
f32 shield_shell_size = 3.0f;
f32 shield_rim_inner_radius = 0.3f;
f32 shield_rim_outer_ratio = 1.125f;
u32 shield_shell_alpha = 0x18000000;
extern vu0_q shield_shell_point_directions[];
extern vu0_q shield_rim_directions[];
vu0_q *shield_shell_point_directions_ptr = shield_shell_point_directions;
vu0_q *shield_rim_directions_ptr = shield_rim_directions;
extern Point shield_shell_points[];
extern Uv shield_shell_uvs[];
extern s16 shield_rim_quad_indices[][4];
extern u64 texture_cache_get_tex0(s32, s32);
extern void gs_set_register_cached(void *, s32, u64, s32);
extern void vu1_add_vertex_streams_packet(s32, void *, void *, void *, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void vu1_sprite_program_setup(void);

static __inline__ void unpack(f32 *x, f32 *y, f32 *z, const vu0_q *v) {
    *x = vec_x(*v);
    *y = vec_y(*v);
    *z = vec_z(*v);
}

static __inline__ void place(f32 *p, vu0_q v) {
    vu0_q out[1];
    f32 x, y, z;

    out[0] = v;
    unpack(&x, &y, &z, &out[0]);
    p[0] = x;
    p[1] = y;
    p[2] = z;
}

/* Draws the hero shield's shell: 290 points turned to face the camera, drawn as three strips,
   then a rim of 32 quads. */
void shield_shell_draw(Obj *moby) {
    Quad quad;
    vu0_q basis[4];
    vu0_q view, side, back, pos, front, right, up, scale;
    ShieldVars *vars;
    u32 color, tint;
    s32 i, j, n;

    for (n = 3; n != -1; n--) {
    }
    vars = moby->vars;
    quad.tag[1] = texture_cache_get_tex0(shield_shell_texture, 1);
    quad.tag[2] = 0xFF9000000260;
    quad.tag[3] = 0x8000000044;
    quad.tag[0] = 0;
    gs_set_register_cached(quad_corners, 0x47, 0x53001, 0);
    pos = vars->position;
    back = vu0_scale_xyz(vars->f40->direction, vu0_const_x(0xBF800000));
    view = vu0_sub_xyz(view_cameras[current_view].f0, pos);
    vu0_normalize(&view);
    front = view;
    side = vu0_cross_xyz(view, back, view);
    vu0_normalize(&side);
    right = side;
    basis[0] = front;
    basis[1] = right;
    up = vu0_cross_xyz(right, front, right);
    basis[2] = up;
    basis[3] = pos;
    scale = vu0_load_x(shield_shell_size);
    front = vu0_scale_xyz(front, scale);
    right = vu0_scale_xyz(right, scale);
    up = vu0_scale_xyz(up, scale);
    basis[0] = front;
    basis[1] = right;
    basis[2] = up;
    color = shield_shell_alpha | vars->color;
    quad.color[3] = color;
    quad.color[2] = color;
    quad.color[1] = color;
    quad.color[0] = color;
    gs_set_register_cached(quad_corners, 6, texture_cache_get_tex0(shield_shell_texture, 1), 0);
    gs_set_register_cached(quad_corners, 0x42, 0x8000000044, 0);
    gs_set_register_cached(quad_corners, 8, 0, 0);
    gs_set_register_cached(quad_corners, 0x14, 0xFF9000000260, 0);
    gs_set_register_cached(quad_corners, 0x4A, 0, 0);
    vu1_sprite_program_setup();
    {
        u32 colors[290];
        Point *points;
        Uv *uvs;

        for (j = 0; j < 290; j++) {
            place(&shield_shell_points[j].x, vu0_turn4(shield_shell_point_directions_ptr[j], basis));
            colors[j] = quad.color[0];
        }
        points = shield_shell_points;
        uvs = shield_shell_uvs;
        vu1_add_vertex_streams_packet(0x94, &points[0], &colors[0], &uvs[0], 1);
        vu1_add_vertex_streams_packet(0x6D, &points[0x92], &colors[0x92], &uvs[0x92], 1);
        vu1_add_vertex_streams_packet(0x24, &points[0xFE], &colors[0xFE], &uvs[0xFE], 1);
    }
    {
        f32 inner, outer;
        quad.tag[1] = texture_cache_get_tex0(0xB, 1);
        quad.tag[3] = 0x8000000048;
        inner = shield_rim_inner_radius;
        outer = inner * shield_rim_outer_ratio;
        tint = vars->color | 0x40000000;
        quad.color[3] = 0;
        quad.color[1] = tint;
        quad.color[0] = tint;
        quad.color[2] = 0;
        for (i = 0; i < 32; i++) {
            for (j = 0; j < 4; j++) {
                s32 scale = shield_rim_quad_indices[i][j];
                if (j >= 2) {
                    quad.v[j] = vu0_scale_xyz(shield_rim_directions_ptr[scale], vu0_float_x(outer));
                } else {
                    quad.v[j] = vu0_scale_xyz(shield_rim_directions_ptr[scale], vu0_float_x(inner));
                }
            }
            quad.uv[0] = 0.5f;
            quad.uv[1] = 0.5f;
            quad.uv[2] = 0.5f;
            quad.uv[3] = 0.5f;
            quad.uv[4] = 0.5f;
            quad.uv[5] = 1.0f;
            quad.uv[6] = 0.5f;
            quad.uv[7] = 1.0f;
            gfx_draw_textured_quad(quad_corners, &quad, basis, 0);
        }
    }
}
