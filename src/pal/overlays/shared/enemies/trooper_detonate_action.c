/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void damage_record_init_level(u8 *, u8 *, s32, f32);
extern void coll_test_sphere(u8 *, s32, u8 *, u8 *, f32);
extern void moby_set_state(u8 *, s32, s32);

/* When the action ends (event 4), damages everything round a point above the moby and sets state
   13, where it breaks apart. */
s32 trooper_detonate_action(u8 *moby, s32 event) {
    u8 scratch[0x40] __attribute__((aligned(16)));
    u8 *pvars;
    u8 *ptr2;
    s32 value3;
    vu0_q vec4;
    vu0_q vec5;
    u8 value6;
    f32 damage;

    pvars = *(u8 **)(moby + 0xAC);
    if (event == 4) {
        ptr2 = (scratch + 0x30);
        *(vu0_q *)(scratch + 0x30) = *(vu0_q *)(moby + 0x10);
        value3 = *(s32 *)(pvars + 0x35C);
        vec4 = vu0_scalar(value3);
        vec5 = vu0_add_z(*(vu0_q *)(scratch + 0x30), vec4);
        *(vu0_q *)(scratch + 0x30) = vec5;
        value6 = *(u8 *)(pvars + 0x350);
        damage = (f32)(value6);
        damage_record_init_level(scratch, moby, 0x801, damage);
        coll_test_sphere(ptr2, 0, moby, scratch, 3.0f);
        moby_set_state(moby, 13, -1);
    }
    return 1;
}
