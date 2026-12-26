/* cflags: @divpad -mvu0-use-vf0-vf13 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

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

extern Moby *moby_array;
extern Strip quad_corners;
extern struct { Spot *value; } quad_uvs;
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
void light_beam_draw_between_mobys(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *owner = &moby_array[vars->from_index];
    vu0_q a[4];
    vu0_q b[4];
    f32 phase;
    vu0_q p0, p1, p2, p3;
    s32 n, m;

    for (n = 3; n != -1; n--) {
    }
    rectangle(a, owner);
    owner = &moby_array[vars->to_index];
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
    gs_set_blend_mode(&quad_corners, 1, 1, 1);
    gs_set_texture(&quad_corners, 0x16);
    quad_corners.colors[0] = 0xFF030303;
    quad_corners.colors[1] = 0xFF030303;
    quad_corners.colors[2] = 0xFF030303;
    quad_corners.colors[3] = 0xFF030303;
    quad_uvs.value[0].u = 0.0f;
    quad_uvs.value[0].v = 0.0f;
    quad_uvs.value[1].u = 0.0f;
    quad_uvs.value[1].v = 1.0f;
    quad_uvs.value[2].u = 1.0f;
    quad_uvs.value[2].v = 0.0f;
    quad_uvs.value[3].u = 1.0f;
    quad_uvs.value[3].v = 1.0f;
    quad_corners.points[0] = a[0];
    quad_corners.points[1] = b[1];
    quad_corners.points[2] = a[1];
    quad_corners.points[3] = b[0];
    draw_buffers_submit(&quad_corners, 4, 1, 1);
    quad_corners.points[0] = a[1];
    quad_corners.points[1] = b[0];
    quad_corners.points[2] = a[2];
    quad_corners.points[3] = b[3];
    draw_buffers_submit(&quad_corners, 4, 1, 1);
    quad_corners.points[0] = a[2];
    quad_corners.points[1] = b[3];
    quad_corners.points[2] = a[3];
    quad_corners.points[3] = b[2];
    draw_buffers_submit(&quad_corners, 4, 1, 1);
    quad_corners.points[0] = a[3];
    quad_corners.points[1] = b[2];
    quad_corners.points[2] = a[0];
    quad_corners.points[3] = b[1];
    draw_buffers_submit(&quad_corners, 4, 1, 1);
}
