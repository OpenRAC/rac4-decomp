/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
typedef struct Player Player;
typedef struct { u8 pad[0x4C]; void *(*get)(Player *); } Methods;
struct Player {
    u8 pad[0x14];
    Methods *methods;
    u8 pad18[0x88];
    vu0_q pos;
    u8 padB0[0x25BD];
    u8 active;
};
extern Player *D_L01_003660F8[];
extern void *D_0021DD9C;
extern u8 D_L01_00222B10;
extern struct { u8 pad[0x150]; s16 width, height; } D_00206A40;
extern void func_0044DE80(u8 *, int, int, int);
extern void func_00449E98(int, int, int, int, u64);

void func_L01_003E9B60(vu0_q *p)
{
    vu0_q scratch[2], ones;
    Player *pl;
    int i;
    ones = vu0_ones();
    pl = D_L01_003660F8[0];
    for (i = 0; i < 10; pl = D_L01_003660F8[++i]) {
        if (pl && pl->active && pl->methods->get(pl) == D_0021DD9C) {
            vu0_q d = vu0_sub_xyz(pl->pos, p[1]);
            d = vu0_mul(d, d);
            scratch[1] = vu0_sqrt_x(&scratch[0], vu0_reduce_xyz(d, ones));
            if (vu0_read_x(scratch[1]) < 15.0f) {
                func_0044DE80(&D_L01_00222B10, 0x42, 0x48, 0);
                func_00449E98(0, D_00206A40.height, 0, D_00206A40.width, (s32)(ee_rgb(128, 128, 128) | ee_alpha(128)));
            }
        }
    }
}
