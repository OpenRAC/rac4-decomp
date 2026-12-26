/* cflags: @divpad -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_07.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 owner_index;
    u8 p8[0xC];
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

/* Draws the four dim sides between a rectangle on the owning moby and a square around a stored
   point, growing out while the phase goes from 1 to 2. */
void light_beam_draw_to_point(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *owner = &moby_array[vars->owner_index];
    vu0_q source[4];
    vu0_q center, place, side, up, offset, front, back, zero, reach;
    f32 grown;
    s32 i, n;

    for (n = 3; n != -1; n--) {
    }
    front = vu0_z_const(0x41C80000);
    back = vu0_z_const(0x41100000);
    source[0] = vu0_join(vu0_xy_const(0xC1B80000, 0x40800000), front);
    source[1] = vu0_join(vu0_xy_const(0x41B80000, 0x40800000), front);
    source[2] = vu0_join(vu0_xy_const(0x41B80000, 0x41000000), back);
    source[3] = vu0_join(vu0_xy_const(0xC1B80000, 0x41000000), back);
    zero = vu0_xy_const(0, 0);
    offset = vu0_join(zero, vu0_z_const(0xC18D999A));
    up = vu0_join(zero, vu0_z_const(0x41180000));
    source[0] = vu0_turn_xyz(source[0], owner->basis);
    source[0] = vu0_add_xyz(source[0], owner->position);
    center = source[0];
    source[1] = vu0_turn_xyz(source[1], owner->basis);
    source[1] = vu0_add_xyz(source[1], owner->position);
    center = vu0_add_xyz(center, source[1]);
    source[2] = vu0_turn_xyz(source[2], owner->basis);
    source[2] = vu0_add_xyz(source[2], owner->position);
    center = vu0_add_xyz(center, source[2]);
    source[3] = vu0_turn_xyz(source[3], owner->basis);
    source[3] = vu0_add_xyz(source[3], owner->position);
    center = vu0_add_xyz(center, source[3]);
    center = vu0_scale_xyz(center, vu0_const_x(0x3E800000));
    offset = vu0_scale_xyz(offset, vu0_const_x(0x3F000000));
    place = vu0_add_xyz(vars->point, offset);
    side = vu0_cross_xyz(up, vu0_sub_xyz(place, center), up);
    vu0_normalize(&side);
    {
        vu0_q end[4];
        vu0_q w0, w1, w2, w3;
        s32 m;

        for (m = 3; m != -1; m--) {
        }
        reach = vu0_const_x(0x40B00000);
        w0 = side;
        w0 = vu0_scale_xyz(w0, reach);
        end[0] = vu0_add_xyz(vu0_sub_xyz(place, w0), up);
        w1 = side;
        w1 = vu0_scale_xyz(w1, reach);
        end[1] = vu0_add_xyz(vu0_add_xyz(place, w1), up);
        w2 = side;
        w2 = vu0_scale_xyz(w2, reach);
        end[2] = vu0_sub_xyz(vu0_add_xyz(place, w2), up);
        w3 = side;
        w3 = vu0_scale_xyz(w3, reach);
        end[3] = vu0_sub_xyz(vu0_sub_xyz(place, w3), up);
        grown = vars->phase;
        if (grown < 1.0f) {
            return;
        }
        if (grown < 2.0f) {
            vu0_q k = vu0_float_x(grown - 1.0f);

            source[0] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(source[0], end[0]), k), end[0]);
            source[1] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(source[1], end[1]), k), end[1]);
            source[2] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(source[2], end[2]), k), end[2]);
            source[3] = vu0_add_xyz(vu0_scale_xyz(vu0_sub_xyz(source[3], end[3]), k), end[3]);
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
        for (i = 0; i < 4; i++) {
            quad_corners.points[0] = *(end + i);
            quad_corners.points[1] = *(end + ((i + 1) & 3));
            quad_corners.points[2] = source[i];
            quad_corners.points[3] = source[(i + 1) & 3];
            draw_buffers_submit(&quad_corners, 4, 1, 1);
        }
    }
}
