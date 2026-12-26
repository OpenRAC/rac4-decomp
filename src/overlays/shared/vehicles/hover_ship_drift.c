/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x2B8];
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 flags;
    u8 pad2DC[4];
    u8 has_ground_below;
} Ship;

typedef struct {
    u8 pad0[0x170];
    Ship *body;
    u8 pad174[0x1D6 - 0x174];
    u8 f1D6;
    u8 pad1D7[0x1FC - 0x1D7];
    s32 thrust;
    u8 pad200[0x22C - 0x200];
    f32 ground_height;
    u8 pad230[0x2A0 - 0x230];
    vu0_q velocity;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *moby;
    u8 pad1C[4];
    vu0_q position;
} Hit;

extern s32 hover_ship_move_and_collide(Object *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Hit collision_hit;

/* Slows a drifting ship down, moves it, and notes whether there is ground right below it. */
s32 hover_ship_drift(Object *o) {
    Vars *vars = o->pvars;
    Ship *ship = vars->body;
    s32 moved;

    vars->velocity = vu0_sub_xy(vars->velocity, vu0_scale_xyz(vars->velocity, vu0_const_x(0x3D4CCCCE)));
    vars->thrust = 0;
    if (fabs_asm(vec_x(vars->velocity)) < 0.001f) {
        vars->velocity = vu0_set_x(vars->velocity, vu0_from_quad(vu0_const_x(0)));
    }
    if (fabs_asm(vec_y(vars->velocity)) < 0.001f) {
        vars->velocity = vu0_set_y(vars->velocity, vu0_const_x(0));
    }
    if (ship->f2BC != 0) {
        vars->velocity = vu0_sub_z(vars->velocity, vu0_float_x(vec_z(vars->velocity) * 0.050000004f));
        if (fabs_asm(vec_z(vars->velocity)) < 0.001f) {
            vars->velocity = vu0_set_z(vars->velocity, vu0_const_x(0));
        }
    } else {
        vu0_q drop = vu0_const_x(0x3B326750);

        vars->velocity = vu0_sub_z(vars->velocity, drop);
        if (ship != 0 && ship->f2BC == 0 && ship->f2B8 == 0) {
            vars->velocity = vu0_sub_z(vars->velocity, drop);
        }
    }
    moved = hover_ship_move_and_collide(o);
    if (moved && ship->f2BC == 0) {
        ship->has_ground_below = 0;
        ship->flags |= 0x800;
    } else {
        vu0_q start[1], end[1];

        start[0] = o->position;
        end[0] = vu0_sub_xyz(start[0], vu0_pack(vu0_xy_zero(), vu0_zw_const(0x40A00000)));
        ship->has_ground_below = 1;
        if (coll_test_line(start, end, 2, o, 0)) {
            vu0_q *hit = &collision_hit.position;

            vars->ground_height = vu0_lane_z(*hit);
            if (vars->f1D6 != 0 || (((Object **)hit)[-2] != 0 && ((Object **)hit)[-2]->class_id == 0x1981)) {
                ship->has_ground_below = 0;
            }
        }
    }
    return moved;
}
