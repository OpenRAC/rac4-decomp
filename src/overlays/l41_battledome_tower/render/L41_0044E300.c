/* cflags: -mvu0-use-vf0-vf7 -fno-gcse */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"

typedef struct {
    f32 u, v;
} TexCoord;

typedef struct {
    u8 pad00[4];
    f32 f04;
    f32 f08;
    u8 pad0C[4];
    u32 f10;
    u8 pad14[0xC];
    vu0_q f20;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Moby;

extern vu0_q *D_00222590;
extern u32 *D_00222594;
extern TexCoord *D_00222598;
extern s32 D_002202B8;
extern f32 D_00388A40[];
extern f32 D_00388B48[];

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
void func_L41_0044E300(Moby *moby, f32 start, f32 end) {
    TexCoord st;
    vu0_q m[4];
    vu0_q near, far, xy, center;
    Vars *vars;
    f32 radius;
    u32 color;
    vu0_q reach;
    vu0_q *points;
    u32 *colors;
    TexCoord *coords;
    const vu0_q *rows;
    s32 i;

    libc_memset(&st, 0, sizeof(st));
    vars = moby->fAC;
    place_matrix(m, moby->fC0);
    m[3] = vars->f20;
    xy = vu0_pair_const_q(0, 0);
    near = vu0_set_zw(near, vu0_join(xy, vu0_pair_mixed(vars->f08 * start, 1.0f)));
    far = vu0_set_zw(far, vu0_join(xy, vu0_pair_mixed(vars->f08 * end, 1.0f)));
    radius = vars->f04;
    if (end > 0.8f) {
        f32 t = (end - 0.8f) * 5.0f;

        t = t * t;
        t = 1.0f - t;
        radius *= t;
    }
    color = vars->f10 | 0xFF000000;
    gs_set_texture(&D_00222590, 0x16);
    rows = moby->fC0;
    reach = vu0_float_x(start);
    gs_set_blend_mode(&D_00222590, 4, 1, 1);
    D_002202B8 |= 1;
    points = D_00222590;
    colors = D_00222594;
    coords = D_00222598;
    for (i = 0; i < 17; i++) {
        vu0_q ring = vu0_join(vu0_quad_floats(D_00388B48[i * 4] * radius, D_00388A40[i * 4] * radius), vu0_pair_const_q(0, 0));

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
    draw_buffers_submit(&D_00222590, 0x22, 1, 1);
    center = vu0_add_xyz(vars->f20, vu0_scale_xyz(vu0_scale_xyz(rows[2], vu0_load_x(vars->f08)), reach));
    points = D_00222590;
    for (i = 0; i < 17; i++) {
        *points = center;
        points += 2;
    }
    draw_arrays_submit(&D_00222590, 0x21, D_00222590 + 1, D_00222594 + 1, D_00222598 + 1, 1, 1);
}
