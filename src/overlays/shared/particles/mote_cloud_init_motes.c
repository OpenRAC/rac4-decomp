/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    s32 on;
    f32 rate;
    u8 pad28[8];
} Mote;

typedef struct {
    u8 pad00[0x10];
    Mote motes[16];
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

extern f32 rand_range(f32, f32);

static __inline__ vu0_q with_w(vu0_q v) {
    return vu0_set_w(v, vu0_w_const(0x3F80));
}

static __inline__ vu0_q lane(f32 value) {
    return vu0_float_x(value);
}

/* Gives each of the moby's sixteen motes that is not set up yet a random place round the origin and a random rate. */
void mote_cloud_init_motes(Moby *moby) {
    Vars *vars = moby->vars;
    Mote *mote = vars->motes;
    s32 i;

    for (i = 0; i < 16; i++, mote++) {
        if (mote->on == 0) {
            mote->on = 1;
            {
                f32 value = rand_range(-0.65f, 0.65f);

                mote->position = vu0_set_x(mote->position, lane(value));
            }
            {
                f32 value = rand_range(-0.65f, 0.65f);

                mote->position = vu0_set_y(mote->position, lane(value));
            }
            {
                f32 value = rand_range(-0.35f, 0.35f);

                mote->position = vu0_set_z(mote->position, lane(value));
            }
            mote->position = with_w(mote->position);
            mote->rate = rand_range(0.087266468f, 0.15998852f);
        }
    }
}
