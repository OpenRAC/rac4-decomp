/* cflags: -mvu0-use-vf0-vf2 -fno-sched-interblock */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q f0;
    vu0_q offset;
    s32 on;
    f32 speed;
    u8 pad28[8];
} Spark;
typedef struct {
    u8 pad0[0x10];
    Spark sparks[16];
} Vars;
typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern f32 rand_range_pal(f32, f32);

static __inline__ void set_x(vu0_q *v, f32 x) {
    *v = vu0_set_x(*v, vu0_float_x(x));
}
static __inline__ void set_y(vu0_q *v, f32 y) {
    *v = vu0_set_y(*v, vu0_float_x(y));
}
static __inline__ void set_z(vu0_q *v, f32 z) {
    *v = vu0_set_z(*v, vu0_float_x(z));
}

/* Starts every idle spark at a random offset with a random speed. */
void mote_cloud_init_motes(Moby *moby) {
    Spark *spark = moby->vars->sparks;
    s32 i;

    for (i = 15; i >= 0; i--, spark++) {
        if (spark->on == 0) {
            spark->on = 1;
            set_x(&spark->offset, rand_range_pal(-0.65f, 0.65f));
            set_y(&spark->offset, rand_range_pal(-0.65f, 0.65f));
            set_z(&spark->offset, rand_range_pal(-0.35f, 0.35f));
            spark->offset = vu0_set_w(spark->offset, vu0_w_const(0x3F80));
            spark->speed = rand_range_pal(0.104719758f, 0.191986233f);
        }
    }
}
