/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    f32 uv[4][2];
    u64 zero;
    u64 texture;
    u64 clamp;
    u64 primitive;
} Quad;

typedef struct {
    u8 p0[0x10];
    vu0_q position;
    vu0_q velocity;
} ShotTrailVars;

typedef struct {
    u8 p0[0xAC];
    ShotTrailVars *vars;
} Moby;

extern u8 quad_corners[4];
s32 shot_trail_blend_fix = 0x30;
u32 shot_trail_color = 0x60406080;
extern vu0_q camera_position[];
extern f32 shot_trail_quad_uvs[4][2];
extern f32 rand_range_signed(f32, f32);
extern u64 texture_cache_get_tex0(s32, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);

/* The difference and the sum of two points. */
static __inline__ void subtract(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

static __inline__ void add(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* The cross product of two vectors. */
static __inline__ void cross(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_cross_xyz(*b, *a, *b);
}

/* Copies a vector. */
static __inline__ void set(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws a shot's trail as two strips that face the camera: a wide one in the trail's colour and a narrow bright one. */
void shot_trail_draw(Moby *moby) {
    Quad quad;
    vu0_q start, end, end_side, start_side, end_core, start_core;
    vu0_q side, view, along, trail;
    ShotTrailVars *vars = moby->vars;
    s32 i, n;

    for (n = 3; n != -1; n--) {
    }
    start = vars->position;
    end = vu0_resize_at(&vars->velocity, -8.0f);
    add(&end, &end, &start);
    trail = vu0_sub_xyz(end, start);
    along = trail;
    side = vu0_sub_xyz(end, camera_position[0]);
    view = vu0_sub_xyz(start, camera_position[0]);
    cross(&side, &trail, &side);
    {
        vu0_q scaled = vu0_resize_at(&side, rand_range_signed(0.1f, 0.2f) + 0.0f);
        set(&end_side, &scaled);
    }
    cross(&side, &along, &view);
    {
        vu0_q scaled = vu0_resize_at(&side, rand_range_signed(0.1f, 0.2f) + 0.0f);
        set(&start_side, &scaled);
    }
    quad.texture = texture_cache_get_tex0(0x3E, 1);
    quad.clamp = 0xFF9000000260;
    quad.primitive = ((u64)shot_trail_blend_fix << 32) | 0x48;
    quad.zero = 0;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = shot_trail_color;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = shot_trail_quad_uvs[i][0];
        quad.uv[i][1] = shot_trail_quad_uvs[i][1];
    }
    subtract(&quad.v[0], &end, &end_side);
    add(&quad.v[1], &end, &end_side);
    subtract(&quad.v[2], &start, &start_side);
    add(&quad.v[3], &start, &start_side);
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
    subtract(&along, &end, &start);
    side = vu0_sub_xyz(end, camera_position[0]);
    view = vu0_sub_xyz(start, camera_position[0]);
    cross(&side, &along, &side);
    {
        vu0_q scaled = vu0_resize_at(&side, rand_range_signed(0.05f, 0.15f) + 0.0f);
        set(&end_core, &scaled);
    }
    cross(&side, &along, &view);
    {
        vu0_q scaled = vu0_resize_at(&side, rand_range_signed(0.05f, 0.15f) + 0.0f);
        set(&start_core, &scaled);
    }
    quad.texture = texture_cache_get_tex0(0x3F, 1);
    quad.clamp = 0xFF9000000260;
    quad.primitive = ((u64)shot_trail_blend_fix << 32) | 0x48;
    quad.zero = 0;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = 0x60DDDDDD;
    for (i = 0; i < 4; i++) {
        quad.uv[i][0] = shot_trail_quad_uvs[i][0];
        quad.uv[i][1] = shot_trail_quad_uvs[i][1];
    }
    subtract(&quad.v[0], &end, &end_core);
    end = vu0_add_xyz(end, end_core);
    quad.v[1] = end;
    subtract(&view, &start, &start_core);
    quad.v[2] = view;
    side = vu0_add_xyz(start, start_core);
    quad.v[3] = side;
    gfx_draw_textured_quad(quad_corners, &quad, 0, 0);
}
