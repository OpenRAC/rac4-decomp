/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    f32 radius;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q top;
    vu0_q base;
} Edge;

typedef struct {
    s32 f00;
    u32 color;
} Shade;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
} Spot;

extern struct {
    Edge *value;
} D_00222410;
extern struct {
    Shade *value;
} D_00222414;
extern struct {
    Spot *value;
} D_00222418;

extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);
extern f32 angle_add(f32, f32);

/* The sum of two vectors. */
static __inline__ void add_at(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

/* Draws the ring of light standing around a moby, sixteen segments of the vars' radius. */
void func_L06_004C8E10(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q centre;
    f32 angle;
    s32 i;

    gs_set_blend_mode(&D_00222410, 1, 1, 1);
    gs_set_texture(&D_00222410, 0x16);
    centre = vu0_add_z(moby->position, vu0_const_x(0x40C00000));
    angle = 0.0f;
    for (i = 0; i < 17; i++) {
        s32 top = i & 1;
        s32 base;
        f32 pair[2];
        s32 vf15;
        u64 zero;
        vu0_q point;

        D_00222414.value[i].f00 = 0;
        D_00222414.value[i].color = 0x80808080;
        D_00222418.value[i].f00 = (u8)top ? 0.0f : 1.0f;
        D_00222418.value[i].f04 = 0.0f;
        base = i & 1;
        D_00222418.value[i].f08 = (u8)base ? 0.0f : 1.0f;
        D_00222418.value[i].f0C = 1.0f;
        zero = vu0_pair_const(0, 0);
        vu0_sin_cos(angle, pair, vf15);
        point = vu0_join(vu0_quad_floats(pair[1], pair[0]), zero);
        point = vu0_scale_xyz(point, vu0_load_x(vars->radius));
        add_at(&D_00222410.value[i].top, &centre, &point);
        add_at(&D_00222410.value[i].base, &moby->position, &point);
        angle = angle_add(angle, 0.3926991f);
    }
    draw_buffers_submit(&D_00222410, 0x22, 1, 1);
}
