/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xBF];
    vu0_q direction;
} Obj;

extern u8 D_00222C20;
extern f32 D_L01_00222C8C;
extern void func_00474368(Obj *, s32, s32);
extern s32 rand_below_pal(s32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void effect_spawn_spark_burst(u8 *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);
extern void sound_play_moby_pal(s32, s32, Obj *);

static __inline__ vu0_q pack_low(u64 xy, vu0_q zw) {
    vu0_q v;
    __asm__("pcpyld %0, %1, %2" : "=r"(v) : "r"(zw), "r"(xy));
    return v;
}

/* Starts the object, then lets it send out sparks against its direction now and then. */
void broken_fixture_spark_update(Obj *obj) {
    switch (obj->state) {
    case 0:
        func_00474368(obj, 1, -1);
        break;
    case 1:
        if (D_L01_00222C8C < 0.9f && rand_below_pal(13) == 0) {
            vu0_q direction = obj->direction;

            direction = vu0_set_xyz(direction, pack_low(vu0_pair_floats(-vec_x(direction), -vec_y(direction)),
                                                        vu0_pair_mixed(-vec_z(direction), 0)));
            direction = vector_limit_length(direction, 0.1200000048f);
            effect_spawn_spark_burst(&D_00222C20, obj->position, direction, 0.15f, 0.2000000179f, 0.0f, 3, 2, 30, 0x50A0A0, 0);
            sound_play_moby_pal(0, 0, obj);
        }
        break;
    }
}
