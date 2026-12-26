/* cflags: -mvu0-use-vf0-vf7 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u8 pad00[8];
    f32 f08;
    f32 radius;
    f32 f10;
    u8 pad14[4];
    u32 color;
    u8 pad1C[4];
    vu0_q center;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *pvars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern vu0_q *quad_corners;
extern u32 *quad_colors;
extern TexCoord *quad_uvs;
extern const f32 ring_cosine_table[];
extern const f32 ring_sine_table[];

extern void libc_memset(void *, s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_arrays_submit(void *, s32, const void *, const void *, const void *, s32, s32);
extern u32 color_mix(u32, u32, f32);
extern s32 lerp_int(s32, s32, f32);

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

/* The point that lies length ahead along the third row. */
static __inline__ vu0_q ahead(vu0_q from, const vu0_q *rows, vu0_q length) {
    return vu0_add_xyz(from, vu0_scale_xyz(rows[2], length));
}

/* Draws the glowing disc of a lamp: a fan of 17 points round a middle that lies a little ahead. While it fades in, a second set of colours is drawn first. far is read before it is set, as on the disc: only its zw comes from here, xy from the ring. */
void lamp_draw_disc(Moby *moby, f32 fade) {
    TexCoord st;
    vu0_q m[4];
    vu0_q step, far, xy, center;
    void *batch = &quad_corners;
    Vars *vars;
    u32 color;
    vu0_q *points;
    u32 *colors;
    TexCoord *coords;
    s32 i;

    libc_memset(&st, 0, sizeof(st));
    vars = moby->pvars;
    color = color_mix(0x90000000, vars->color | 0xFF000000, fade);
    step = vu0_const_x(0x3DCCCCCD);
    xy = vu0_pair_const_q(0, 0);
    far = vu0_set_zw(far, vu0_join(xy, vu0_pair_const_q(0, 0x3F800000)));
    center = ahead(vars->center, moby->basis, step);
    place_matrix(m, moby->basis);
    m[3] = vars->center;
    points = quad_corners;
    colors = quad_colors;
    coords = quad_uvs;
    for (i = 0; i < 17; i++) {
        points[0] = center;
        colors[0] = color;
        coords[0] = st;
        far = vu0_set_xy(far, vu0_join(vu0_quad_floats(ring_sine_table[i * 4] * vars->radius, ring_cosine_table[i * 4] * vars->radius), vu0_pair_const_q(0, 0)));
        points[1] = transform(far, m);
        colors[1] = color;
        coords[1] = st;
        points += 2;
        colors += 2;
        coords += 2;
    }
    gs_set_texture(&quad_corners, 0x16);
    if (fade >= 1.0f) {
        gs_set_blend_mode(&quad_corners, 4, 1, 1);
        draw_arrays_submit(batch, 0x21, quad_corners + 1, quad_colors + 1, quad_uvs + 1, 1, 1);
    } else {
        s32 second = 36;

        color = (color & 0xFFFFFF) | (lerp_int(0, 0x80, fade) << 24);
        colors = &quad_colors[second];
        for (i = 0; i < 17; i++) {
            colors[0] = color;
            colors[1] = color;
            colors += 2;
        }
        gs_set_blend_mode(&quad_corners, 2, 1, 1);
        draw_arrays_submit(batch, 0x21, quad_corners + 1, &quad_colors[second], quad_uvs + 1, 1, 1);
        gs_set_blend_mode(batch, 8, 1, 1);
        draw_arrays_submit(batch, 0x21, quad_corners + 1, quad_colors + 1, quad_uvs + 1, 1, 1);
    }
}
