/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

/* A textured quad as the draw routine takes it: corners, colors, places in the texture and four GS registers. */
typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 f70;
    u64 tex0_register;
    u64 tex1_register;
    u64 alpha_register;
} GsQuad;

/* Three axes. */
typedef struct {
    vu0_q row[3];
} Rows;

/* A corner of the mesh: which point, and which place in the texture. */
typedef struct {
    s16 vertex;
    s16 uv;
} Corner;

/* What the object keeps for itself. */
typedef struct {
    s32 alpha;
} Vars;

/* An object of the level: its place, what it keeps for itself,
 * and its three axes. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_textured_quad(void *, GsQuad *, s32, s32);
extern vu0_q camera_position;
extern Corner quad_mesh_b_faces[50][4];
extern f32 quad_mesh_b_texcoords[][2];
extern s32 quad_corners;

/* The points of the mesh, the direction each quad faces, and the middle of each quad. */
extern vu0_q quad_mesh_b_points_array[];
extern vu0_q quad_mesh_b_normals_array[];
extern vu0_q quad_mesh_b_centers_array[];
vu0_q *quad_mesh_b_points = quad_mesh_b_points_array;
vu0_q *quad_mesh_b_normals = quad_mesh_b_normals_array;
vu0_q *quad_mesh_b_centers = quad_mesh_b_centers_array;

/* A vector scaled to length 1. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize_over(p);
    return r;
}

/* The scalar product of two vectors. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return saved[0];
}

/* Turns and moves a point by a matrix. */
static __inline__ void transform_to(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    *out = vu0_turn4(v, m);
    r[0] = *out;
}

/* Builds a matrix from three axes and a position. */
static __inline__ void place(vu0_q *m, const vu0_q *basis, const vu0_q *position) {
    m[0] = basis[0];
    m[1] = basis[1];
    m[2] = basis[2];
    m[3] = *position;
}

/*
 * A corner of the mesh in its own size: the scale is 1.
 * The constant is a macro, so GCC's table of common expressions knows it by its source line. The line (98 to 114) decides
 * the order of two spill slots in the frame: keep it there.
 * `quad_mesh_a_draw` is the same routine for another mesh; its line must be 86 to 98.
 */
static __inline__ void put_unit(vu0_q *out, const f32 *v) {
    *out = vu0_scale_xyz(*(const vu0_q *)v, vu0_const_x(0x3F800000));
}

/* Draws a fixed mesh of 50 textured quads in the frame of the object, in blue with the opacity of the object and
   transparent along one edge. */
void quad_mesh_b_draw(Moby *moby) {
    GsQuad quad;
    vu0_q matrix[4];
    vu0_q *m;
    Vars *vars;
    s32 i, j, n;

    for (n = 3; n != -1; n--) {
    }
    vars = moby->vars;
    quad.tex0_register = texture_cache_get_tex0(0xF, 1);
    quad.tex1_register = 0xFF9000000260UL;
    quad.alpha_register = 0x8000000048UL;
    quad.f70 = 0;
    place(matrix, moby->basis, &moby->position);
    ((f32 *)&matrix[3])[3] = 1.0f;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = (vars->alpha << 24) | 0xFF0000;
    m = matrix;
    for (i = 0; i < 50; i++) {
        vu0_q point, way, turned;

        put_unit(&point, (f32 *)&quad_mesh_b_centers[i]);
        transform_to(&turned, point, matrix);
        way = turned;
        way = vu0_sub_xyz(way, camera_position);
        way = unit_of(way);
        point = vu0_turn(quad_mesh_b_normals[i], m);
        dot(way, point);
        for (j = 0; j < 4; j++) {
            s32 a = quad_mesh_b_faces[i][j].vertex;
            s32 b = quad_mesh_b_faces[i][j].uv;
            const f32 *v = (const f32 *)((a << 4) + (s32)quad_mesh_b_points);

            put_unit(&turned, v);
            quad.corner[j] = turned;
            quad.uv[j][0] = quad_mesh_b_texcoords[b][0];
            quad.uv[j][1] = quad_mesh_b_texcoords[b][1];
            if (((f32 *)v)[2] == 0.001432f) {
                quad.color[j] = 0xFF0000;
            }
        }

        gfx_draw_textured_quad(&quad_corners, &quad, matrix, 0);
    }
}
