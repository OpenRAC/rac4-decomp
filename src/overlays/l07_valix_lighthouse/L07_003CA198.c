/* cflags: @divpad -mvu0-use-vf0-vf13 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 from_index;
    s32 to_index;
    u8 pC[8];
    f32 phase;
    u8 p18[8];
    vu0_q point;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q position;
    u8 p20[0xAC - 0x20];
    Vars *vars;
    u8 pB0[0x10];
    vu0_q basis[3];
    u8 pF0[0x10];
} Moby;

typedef struct {
    vu0_q *points;
    s32 *colors;
} Strip;

typedef struct { f32 u, v; } Spot;

extern Moby *D_00222614;
extern Strip D_00222410;
extern struct { Spot *value; } D_00222418;
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture(void *, s32);
extern void draw_buffers_submit(void *, s32, s32, s32);

/* The rectangle in front of an object, in the world. */
static __inline__ void rectangle(vu0_q *corner, const Moby *owner) {
    vu0_q front, back;

    front = vu0_z_const(0x41C80000);
    back = vu0_z_const(0x41100000);
    corner[0] = vu0_join(vu0_xy_const(0xC1B80000, 0x40800000), front);
    corner[1] = vu0_join(vu0_xy_const(0x41B80000, 0x40800000), front);
    corner[2] = vu0_join(vu0_xy_const(0x41B80000, 0x41000000), back);
    corner[3] = vu0_join(vu0_xy_const(0xC1B80000, 0x41000000), back);
    corner[0] = vu0_turn_xyz(corner[0], owner->basis);
    corner[0] = vu0_add_xyz(corner[0], owner->position);
    corner[1] = vu0_turn_xyz(corner[1], owner->basis);
    corner[1] = vu0_add_xyz(corner[1], owner->position);
    corner[2] = vu0_turn_xyz(corner[2], owner->basis);
    corner[2] = vu0_add_xyz(corner[2], owner->position);
    corner[3] = vu0_turn_xyz(corner[3], owner->basis);
    corner[3] = vu0_add_xyz(corner[3], owner->position);
}

/* Draws the four dim sides between the rectangles of two mobys, growing from the first to the
   second while the phase goes from 2 to 3. */
void func_L07_003CA198(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *owner = &D_00222614[vars->from_index];
    vu0_q a[4];
    vu0_q b[4];
    f32 phase;
    vu0_q p0, p1, p2, p3;
    s32 n, m;

    for (n = 3; n != -1; n--) {
    }
    rectangle(a, owner);
    owner = &D_00222614[vars->to_index];
    for (m = 3; m != -1; m--) {
    }
    rectangle(b, owner);
    p1 = a[1];
    p0 = a[0];
    p2 = a[2];
    p3 = a[3];
    phase = vars->phase;
    if (phase < 2.0f) {
        return;
    }
    if (phase < 3.0f) {
        vu0_q k = vu0_float_x(phase - 2.0f);

        b[0] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(b[0], p0), k), p0);
        b[1] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(b[1], p1), k), p1);
        b[2] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(b[2], p2), k), p2);
        b[3] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(b[3], p3), k), p3);
    }
    gs_set_blend_mode(&D_00222410, 1, 1, 1);
    gs_set_texture(&D_00222410, 0x16);
    D_00222410.colors[0] = 0xFF030303;
    D_00222410.colors[1] = 0xFF030303;
    D_00222410.colors[2] = 0xFF030303;
    D_00222410.colors[3] = 0xFF030303;
    D_00222418.value[0].u = 0.0f;
    D_00222418.value[0].v = 0.0f;
    D_00222418.value[1].u = 0.0f;
    D_00222418.value[1].v = 1.0f;
    D_00222418.value[2].u = 1.0f;
    D_00222418.value[2].v = 0.0f;
    D_00222418.value[3].u = 1.0f;
    D_00222418.value[3].v = 1.0f;
    D_00222410.points[0] = a[0];
    D_00222410.points[1] = b[1];
    D_00222410.points[2] = a[1];
    D_00222410.points[3] = b[0];
    draw_buffers_submit(&D_00222410, 4, 1, 1);
    D_00222410.points[0] = a[1];
    D_00222410.points[1] = b[0];
    D_00222410.points[2] = a[2];
    D_00222410.points[3] = b[3];
    draw_buffers_submit(&D_00222410, 4, 1, 1);
    D_00222410.points[0] = a[2];
    D_00222410.points[1] = b[3];
    D_00222410.points[2] = a[3];
    D_00222410.points[3] = b[2];
    draw_buffers_submit(&D_00222410, 4, 1, 1);
    D_00222410.points[0] = a[3];
    D_00222410.points[1] = b[2];
    D_00222410.points[2] = a[0];
    D_00222410.points[3] = b[1];
    draw_buffers_submit(&D_00222410, 4, 1, 1);
}
