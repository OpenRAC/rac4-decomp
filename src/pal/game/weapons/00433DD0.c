/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Moby;

typedef struct {
    vu0_q f0;
    u8 pad10[4];
    s32 f14;
    u8 pad18;
    u8 f19;
} Hit;

extern s32 is_online_game;

/* Sets the push of a hit from one object towards another, and marks it as strong. */
void func_00433DD0__pal(Moby *from, Moby *to, Hit *hit, s32 strong) {
    if (is_online_game == 0) {
        vu0_q start = from->f10;
        vu0_q direction = vu0_sub_xyz(to->f10, start);

        vu0_normalize(&direction);
        hit->f0 = vu0_scale_xyz(vu0_scale_xyz(direction, vu0_float_x(hit->f19)), vu0_const_x(0x3DA3D70B));
    }
    if (strong > 0) {
        hit->f14 |= 0x20;
    }
}
