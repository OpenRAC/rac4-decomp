/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    f32 height;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

extern s32 game_frame_count;
extern f32 D_L13_002223D0[];
extern vu0_q *D_L00_00222350;
extern u32 *D_L00_00222354;
extern f32 (*D_L00_00222358)[2];
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

#define SIN_COS(s, c, angle)                   \
    {                                          \
        lanes = vu0_call_c60_vf(angle, vf15);     \
        sc[0] = vec_x(lanes);                  \
        sc[1] = vec_x(__builtin_prot3w(lanes)); \
        s = sc[0];                             \
        c = sc[1];                             \
    }

/* The rotation matrix of three angles. */
static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    vu0_q vf15;
    vu0_q lanes;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    SIN_COS(sx, cx, angle[0]) SIN_COS(sy, cy, angle[1]) SIN_COS(sz, cz, angle[2])
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* The sum of two vectors in x, y and z. */
static __inline__ vu0_q add(const vu0_q *a, const vu0_q *b) {
    return vu0_add_xyz(*a, *b);
}

/* How far a counter has gone through a period of frames, from 0 to 1. */
static __inline__ f32 fraction(s32 n, const s32 *whole) {
    return (f32)(n % *whole) / (f32)*whole;
}

/* Draws an upright tube of 24 sides around an object three times: twice with a texture that turns, once in black. */
void lift_energy_tube_draw(Moby *moby) {
    f32 angle[4];
    vu0_q m[3];
    vu0_q position;
    vu0_q low, high;
    f32 start, phase;
    f32 step = 0.041666668f, repeat = 4.0f;
    s32 i;
    s32 frames = 150;

    {
        vu0_q xy = vu0_pair_const_q(0x402CCCCD, 0);

        low = vu0_join(xy, vu0_pair_const_q(0, 0x3F800000));
        high = vu0_join(xy, vu0_load_pair(moby->vars->height, D_L13_002223D0[0]));
    }
    position = moby->position;
    angle[0] = 0.0f;
    angle[1] = 0.0f;
    angle[2] = 0.2617994f;
    angle[3] = 0.0f;
    euler_basis(m, angle);
    start = fraction(game_frame_count, &frames);
    phase = start;
    D_L00_00222350[0] = add(&low, &position);
    D_L00_00222354[0] = 0x30000000;
    D_L00_00222358[0][0] = phase;
    D_L00_00222358[0][1] = 0.0f;
    D_L00_00222350[1] = add(&high, &position);
    D_L00_00222354[1] = 0x30000000;
    D_L00_00222358[1][0] = phase;
    D_L00_00222358[1][1] = repeat;
    for (i = 2; i < 50; i += 2) {
        phase += step;
        low = vu0_turn_xyz(low, m);
        high = vu0_turn_xyz(high, m);
        D_L00_00222350[i] = add(&low, &position);
        D_L00_00222354[i] = 0x30000000;
        D_L00_00222358[i][0] = phase;
        D_L00_00222358[i][1] = 0.0f;
        D_L00_00222350[i + 1] = add(&high, &position);
        D_L00_00222354[i + 1] = 0x30000000;
        D_L00_00222358[i + 1][0] = phase;
        D_L00_00222358[i + 1][1] = start + repeat;
    }
    gs_set_blend_mode(&D_L00_00222350, 2, 1, 1);
    gs_set_texture_pal(&D_L00_00222350, 0x32);
    draw_buffers_submit(&D_L00_00222350, i, 1, 1);
    phase = -start;
    D_L00_00222354[0] = 0x40101010;
    D_L00_00222358[0][0] = phase;
    D_L00_00222358[0][1] = repeat;
    D_L00_00222354[1] = 0x40101010;
    D_L00_00222358[1][0] = phase;
    D_L00_00222358[1][1] = 0.0f;
    for (i = 2; i < 50; i += 2) {
        phase += step;
        D_L00_00222354[i] = 0x40101010;
        D_L00_00222358[i][0] = phase;
        D_L00_00222358[i][1] = repeat;
        D_L00_00222354[i + 1] = 0x40101010;
        D_L00_00222358[i + 1][0] = phase;
        D_L00_00222358[i + 1][1] = 0.0f;
    }
    gs_set_blend_mode(&D_L00_00222350, 0, 1, 1);
    draw_buffers_submit(&D_L00_00222350, i, 1, 1);
    for (i = 0; i < 50; i++) {
        D_L00_00222354[i] = 0x90000000;
    }
    gs_set_blend_mode(&D_L00_00222350, 1, 1, 1);
    draw_buffers_submit(&D_L00_00222350, i, 1, 1);
}
