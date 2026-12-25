/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x2B8];
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 f2D8;
    u8 pad2DC[4];
    u8 f2E0;
} Ship;

typedef struct {
    u8 pad0[0x170];
    Ship *f170;
    u8 pad174[0x1D6 - 0x174];
    u8 f1D6;
    u8 pad1D7[0x1FC - 0x1D7];
    s32 f1FC;
    u8 pad200[0x22C - 0x200];
    f32 f22C;
    u8 pad230[0x2A0 - 0x230];
    vu0_q f2A0;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Vars *fAC;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
} Object;

typedef struct {
    u8 pad0[0x18];
    Object *f18;
    u8 pad1C[4];
    vu0_q f20;
} Hit;

extern s32 hover_ship_move_and_collide(Object *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern Hit D_L01_00242440;

/* Slows a drifting ship down, moves it, and notes whether there is ground right below it. */
s32 func_L05_00467238(Object *o) {
    Vars *vars = o->fAC;
    Ship *ship = vars->f170;
    s32 moved;

    vars->f2A0 = vu0_sub_xy(vars->f2A0, vu0_scale_xyz(vars->f2A0, vu0_const_x(0x3D75C290)));
    vars->f1FC = 0;
    if (fabs_asm(vec_x(vars->f2A0)) < 0.001f) {
        vars->f2A0 = vu0_set_x(vars->f2A0, vu0_from_quad(vu0_const_x(0)));
    }
    if (fabs_asm(vec_y(vars->f2A0)) < 0.001f) {
        vars->f2A0 = vu0_set_y(vars->f2A0, vu0_const_x(0));
    }
    if (ship->f2BC != 0) {
        vars->f2A0 = vu0_sub_z(vars->f2A0, vu0_float_x(vec_z(vars->f2A0) * 0.060000002f));
        if (fabs_asm(vec_z(vars->f2A0)) < 0.001f) {
            vars->f2A0 = vu0_set_z(vars->f2A0, vu0_const_x(0));
        }
    } else {
        vu0_q drop = vu0_const_x(0x3B807358);

        vars->f2A0 = vu0_sub_z(vars->f2A0, drop);
        if (ship != 0 && ship->f2BC == 0 && ship->f2B8 == 0) {
            vars->f2A0 = vu0_sub_z(vars->f2A0, drop);
        }
    }
    moved = hover_ship_move_and_collide(o);
    if (moved && ship->f2BC == 0) {
        ship->f2E0 = 0;
        ship->f2D8 |= 0x800;
    } else {
        vu0_q start[1], end[1];

        start[0] = o->f10;
        end[0] = vu0_sub_xyz(start[0], vu0_pack(vu0_xy_zero(), vu0_zw_const(0x40A00000)));
        ship->f2E0 = 1;
        if (coll_test_line(start, end, 2, o, 0)) {
            vu0_q *hit = &D_L01_00242440.f20;

            vars->f22C = vu0_lane_z(*hit);
            if (vars->f1D6 != 0 || (((Object **)hit)[-2] != 0 && ((Object **)hit)[-2]->fBC == 0x1981)) {
                ship->f2E0 = 0;
            }
        }
    }
    return moved;
}
