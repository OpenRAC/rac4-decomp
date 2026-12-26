/* cflags: @divpad -mvu0-use-vf0-vf3 -malign-loops=2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad000[0x50];
    vu0_q home;
    u8 pad060[0x123 - 0x60];
    u8 kind;
    u8 pad124[0x1C0 - 0x124];
    f32 heading;
    u8 pad1C4[0x498 - 0x1C4];
    f32 rate;
    u8 pad49C[0x500 - 0x49C];
    vu0_q goal;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
} Object;

extern f32 math_atan2_pal(f32, f32);
extern void moby_launch_forward(void *, f32, f32);
extern f32 moby_compute_anim_time(void *);
extern void moby_walk_to_pal(void *, vu0_q, f32);
extern void moby_jump_sync_anim(void *, f32, f32, f32);
extern void moby_stop_action(void *, s32, s32);
extern void func_00474368(void *, s32, s32);

static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    a = vu0_sub_xyz(a, b);
    a = vu0_mul(a, a);
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(a), saved));
}

/* Action handler for the leap: turns to the goal, moves towards it while running, stops near the
   point at pvar 0x50, and at the end sets state 13 (the explosion). */
s32 trooper_leap_action(Object *moby, s32 event) {
    Vars *pvars = moby->vars;

    switch (event) {
    case 0: {
        vu0_q goal = pvars->goal;
        vu0_q position = moby->position;

        pvars->heading = math_atan2_pal(vec_x(goal) - vec_x(position), vec_y(goal) - vec_y(position));
        moby_launch_forward(moby, 0.24000001f, 0.14000002f);
        break;
    }
    case 1:
        if (moby_compute_anim_time(moby) < 16.0f) {
            moby_walk_to_pal(moby, pvars->goal, pvars->rate * 0.020000001f);
        }
        moby_jump_sync_anim(moby, 16.0f, 21.0f, 25.0f);
        if (flat_distance(moby->position, pvars->home) < 0.5f) {
            moby_stop_action(moby, pvars->kind, 0);
        }
        break;
    case 4:
        func_00474368(moby, 13, -1);
        break;
    }
    return 1;
}
