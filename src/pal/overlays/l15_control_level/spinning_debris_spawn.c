/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    vu0_q origin;
    vu0_q f20;
    vu0_q f30;
    vu0_q f40;
    vu0_q spin;
    f32 f60;
    f32 height;
    s32 f68;
    s32 f6C;
    s32 f70;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    s16 f32;
    u8 pad34[0x78];
    Vars *vars;
} Moby;

extern Moby *moby_spawn_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 D_002225A0;
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, s32, f32, f32, f32, s32, s32, s32, s32);

static __inline__ void set_w(vu0_q *v, f32 w) {
    *v = vu0_set_w(*v, vu0_w_float(w));
}

/* Throws a spinning piece of debris from a position with a velocity, leaving a trail; it is gone below its floor. */
Moby *spinning_debris_spawn(vu0_q *position, vu0_q *velocity, vu0_q *origin, s32 a, s32 b) {
    Moby *moby = moby_spawn_pal(0x26B2, 0x80);

    if (moby != 0) {
        Vars *pvars;
        f32 x, y, z, height;

        moby->f32 = 0;
        moby->f30 = 0xFF;
        moby->f31 = 0;
        moby->state = 0;
        pvars = moby->vars;
        moby->position = *position;
        pvars->origin = *origin;
        qzero_r(&pvars->f20);
        qzero_r(&pvars->f30);
        qzero_r(&pvars->f40);
        x = rand_range_pal(180.0f, 360.0f);
        y = rand_range_pal(180.0f, 360.0f);
        z = rand_range_pal(180.0f, 360.0f);
        pvars->spin = vu0_join(vu0_quad_floats(x, y), vu0_quad_floats(z, rand_range_pal(180.0f, 360.0f)));
        set_w(&pvars->f20, rand_range_pal(-3.1415927f, 3.1415927f));
        set_w(&pvars->f30, rand_range_pal(-3.1415927f, 3.1415927f));
        set_w(&pvars->f40, rand_range_pal(-3.1415927f, 3.1415927f));
        set_w(&pvars->origin, rand_range_pal(-3.1415927f, 3.1415927f));
        pvars->velocity = vu0_resize_at(velocity, rand_range_pal(0.8000001f, 0.90000004f));
        effect_spawn_spark_burst(&D_002225A0, *position, pvars->velocity, 0x1E, 0.01f, 0.1f, 2.0f, 0x1E, 0x3C, -1, 0);
        pvars->f60 = rand_range_pal(5.0f, 10.0f);
        pvars->f68 = a;
        height = vu0_lane_z(*origin);
        pvars->height = height + rand_range_pal(6.0f, 10.0f);
        pvars->f6C = b;
        pvars->f70 = -1;
        pvars->velocity = vu0_set_w(pvars->velocity, vu0_w_bits(0));
    }
    return moby;
}
