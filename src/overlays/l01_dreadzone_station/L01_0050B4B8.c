/* cflags: @divpad -mvu0-use-vf0-vf5 -mno-split-addresses */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x720];
    vu0_q target;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xD0 - 0xB0];
    vu0_q aim;
} Moby;

extern vu0_q D_00223DB0;
extern f32 func_00472630(f32, f32);
extern void func_L01_005900D8(vu0_q *, f32);

/* Sets the point the moby heads for: the origin, a point ahead along its aim or one around the origin. */
void func_L01_0050B4B8(Moby *moby, s32 mode)
{
    Vars *vars = moby->vars;
    vu0_q spot;

    if (mode == 0) {
        vars->target = D_00223DB0;
    } else if (mode == 1) {
        vu0_q ahead = vu0_resize_at(&moby->aim, func_00472630(10.0f, 20.0f));

        spot = vu0_add_xyz(moby->pos, ahead);
        vars->target = spot;
    } else if (mode == 2) {
        func_L01_005900D8(&spot, 12.5f);
        spot = vu0_add_xyz(spot, D_00223DB0);
        vars->target = spot;
    }
}
