/* cflags: -mvu0-use-vf0-vf4 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct { u8 pad00[0x60]; s32 pieces[4]; } Vars;
struct Moby {
    u8 pad00[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q rows[3];
    u8 padF0[0xF8 - 0xF0];
    f32 yaw;
    u8 padFC[0x100 - 0xFC];
};

extern Moby *moby_array;
extern f32 angle_wrap_floor(f32);

/* Place the four parts around the object, turned with it. */
void timed_vanish_place_parts(Moby *moby)
{
    s32 i;
    Vars *vars = moby->vars;

    for (i = 0; i < 4; i++) {
        Moby *part = (Moby *)((u8 *)moby_array + (vars->pieces[i] << 8));
        if (part != 0 && part->state != 0xFE && part->state != 0xFD) {
            vu0_q v = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0x40666666, 0));
            f32 d = (i & 2) ? -1.0f : 1.0f;

            if (i & 1) {
                v = vu0_set_y(v, vu0_float_x(d * 8.0f));
            } else {
                v = vu0_set_x(v, vu0_float_x(d * 8.0f));
            }
            part->pos = vu0_add_xyz(moby->pos, vu0_turn_xyz(v, moby->rows));
            part->yaw = angle_wrap_floor(moby->yaw + i * 1.5707964f);
        }
    }
}
