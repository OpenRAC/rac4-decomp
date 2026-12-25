/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x1D];
    u8 f1D;
    u8 pad1E;
    u8 f1F;
    s32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    s32 f30;
    s32 f34;
    f32 f38;
    f32 f3C;
    u8 pad40[0x20];
    vu0_q f60;
    vu0_q f70;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *fAC;
    u8 padB0[8];
    s32 fB8;
} Moby;

extern f32 rand_angle(void);

/* Sets up an effect of a moby: its position, its unit direction, its two sizes and its two colours. */
void func_L01_00441938(Moby *moby, vu0_q position, vu0_q *direction, s32 kind, s32 color, s32 color2, f32 width, f32 height,
                       f32 f38, f32 f3C) {
    Vars *vars = moby->fAC;

    vars->f60 = position;
    vars->f20 = kind;
    if (kind >= 0) {
        vars->f60 = vu0_set_w(vars->f60, vu0_w_bits(0x3F800000));
    }
    vars->f1F = 0;
    vars->f24 = width;
    vars->f28 = height;
    if (direction) {
        vars->f70 = *direction;
        vu0_normalize(&vars->f70);
        vars->f1F = 1;
        vars->f70 = vu0_set_w(vars->f70, vu0_w_bits(0));
    } else {
        if (moby->fB8 == 0) {
            return;
        }
        vars->f1F = 0;
        vars->f70 = vu0_pack(vu0_pair_const(0x3F800000, 0), vu0_pair_const(0, 0));
    }
    if (color) {
        vars->f30 = color;
    } else {
        vars->f30 = 0x20808080;
    }
    vars->f2C = rand_angle();
    if (color2) {
        vars->f34 = color2;
    } else {
        vars->f34 = 0x40808080;
    }
    vars->f1D = 1;
    vars->f3C = f3C;
    vars->f38 = f38;
}
