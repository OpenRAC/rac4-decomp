/* cflags: -mvu0-use-vf0-vf7 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u8 pad00[4];
    f32 radius;
    f32 f08;
    u8 pad0C[4];
    u32 color;
    u8 pad14[0xC];
    vu0_q position;
} LightVars;

typedef struct {
    u8 pad00[0xAC];
    LightVars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern TexCoord *quad_uvs;
extern s32 screen_capture_effect_flags_l41;
extern f32 circle_cosines[];
extern f32 circle_sines[];

extern void libc_memset(void *, s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);

/* The point v through the matrix m. */
static __inline__ vu0_q transform(vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    return r[0];
}

/* The three rows of an object as a matrix. */
static __inline__ void place_matrix(vu0_q *m, const vu0_q *rows) {
    m[0] = rows[0];
    m[1] = rows[1];
    m[2] = rows[2];
    vu0_store_unit(&m[3]);
}

/* Draws the cone of light in front of a lamp: a ring of 17 pairs from near to far, then a fan from its middle. near and far are read before they are set, as on the disc: only their zw comes from here, xy from the ring. */
void light_cone_draw(Moby *moby, f32 start, f32 end) {
    TexCoord st;
    vu0_q m[4];
    vu0_q near, far, xy, center;
    LightVars *vars;
    f32 radius;
    u32 color;
    vu0_q reach;
    vu0_q *points;
    u32 *colors;
    TexCoord *coords;
    const vu0_q *rows;
    s32 i;

    libc_memset(&st, 0, sizeof(st));
    vars = moby->pvars;
    place_matrix(m, moby->basis);
    m[3] = vars->position;
    xy = vu0_pair_const_q(0, 0);
    near = vu0_set_zw(near, vu0_join(xy, vu0_pair_mixed(vars->f08 * start, 1.0f)));
    far = vu0_set_zw(far, vu0_join(xy, vu0_pair_mixed(vars->f08 * end, 1.0f)));
    radius = vars->radius;
    if (end > 0.8f) {
        f32 t = (end - 0.8f) * 5.0f;

        t = t * t;
        t = 1.0f - t;
        radius *= t;
    }
    color = vars->color | 0xFF000000;
    gs_set_texture(&quad_corners, 0x16);
    rows = moby->basis;
    reach = vu0_float_x(start);
    gs_set_blend_mode(&quad_corners, 4, 1, 1);
    screen_capture_effect_flags_l41 |= 1;
    points = quad_corners;
    colors = quad_colors;
    coords = quad_uvs;
    for (i = 0; i < 17; i++) {
        vu0_q ring = vu0_join(vu0_quad_floats(circle_sines[i * 4] * radius, circle_cosines[i * 4] * radius), vu0_pair_const_q(0, 0));

        far = vu0_set_xy(far, ring);
        near = vu0_set_xy(near, ring);
        points[0] = transform(far, m);
        colors[0] = color;
        coords[0] = st;
        points[1] = transform(near, m);
        colors[1] = color;
        coords[1] = st;
        points += 2;
        colors += 2;
        coords += 2;
    }
    draw_buffers_submit(&quad_corners, 0x22, 1, 1);
    center = vu0_add_xyz(vars->position, vu0_scale_xyz(vu0_scale_xyz(rows[2], vu0_load_x(vars->f08)), reach));
    points = quad_corners;
    for (i = 0; i < 17; i++) {
        *points = center;
        points += 2;
    }
    draw_arrays_submit(&quad_corners, 0x21, quad_corners + 1, quad_colors + 1, quad_uvs + 1, 1, 1);
}
