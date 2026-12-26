/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x1D];
    u8 f1D;
    u8 pad1E;
    u8 f1F;
    s32 kind;
    f32 width;
    f32 height;
    f32 roll;
    s32 color;
    s32 second_color;
    f32 f38;
    f32 f3C;
    u8 pad40[0x20];
    vu0_q position;
    vu0_q direction;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *pvars;
    u8 padB0[8];
    s32 parent;
} Moby;

extern f32 rand_angle(void);

/* Sets up an effect of a moby: its position, its unit direction, its two sizes and its two colours. */
void flash_init_vars(Moby *moby, vu0_q position, vu0_q *direction, s32 kind, s32 color, s32 color2, f32 width, f32 height,
                       f32 f38, f32 f3C) {
    Vars *vars = moby->pvars;

    vars->position = position;
    vars->kind = kind;
    if (kind >= 0) {
        vars->position = vu0_set_w(vars->position, vu0_w_bits(0x3F800000));
    }
    vars->f1F = 0;
    vars->width = width;
    vars->height = height;
    if (direction) {
        vars->direction = *direction;
        vu0_normalize(&vars->direction);
        vars->f1F = 1;
        vars->direction = vu0_set_w(vars->direction, vu0_w_bits(0));
    } else {
        if (moby->parent == 0) {
            return;
        }
        vars->f1F = 0;
        vars->direction = vu0_pack(vu0_pair_const(0x3F800000, 0), vu0_pair_const(0, 0));
    }
    if (color) {
        vars->color = color;
    } else {
        vars->color = 0x20808080;
    }
    vars->roll = rand_angle();
    if (color2) {
        vars->second_color = color2;
    } else {
        vars->second_color = 0x40808080;
    }
    vars->f1D = 1;
    vars->f3C = f3C;
    vars->f38 = f38;
}
