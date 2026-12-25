/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    vu0_q velocity;
    f32 gravity;
    u8 pad14[4];
    f32 spin_x;
    f32 spin_y;
} Type1;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    Type1 *fAC;
    u8 padB0[0x40];
    f32 fF0;
    f32 fF4;
} Type2;

extern vu0_q coll_normal;
extern f32 func_00454328(f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_004E2EF0(s32, s32, void *);
extern vu0_q func_004FF150__pal(vu0_q, vu0_q);
extern vu0_q func_L01_005A3878(void *, vu0_q, f32);

static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Moves a tumbling piece one step: it turns, bounces off what it meets with four fifths of its
   speed, and falls. */
void func_L01_004648A8__pal(Type2 *moby) {
    Type1 *pvars = moby->fAC;
    struct {
        vu0_q q;
    } previous;

    moby->fF0 = func_00454328(moby->fF0, pvars->spin_x);
    moby->fF4 = func_00454328(moby->fF4, pvars->spin_y);
    previous.q = moby->f10;
    moby->f10 = vu0_add_xyz(moby->f10, pvars->velocity);
    if (coll_test_line(&previous, &moby->f10, 2, moby, 0)) {
        func_004E2EF0(0, 0, moby);
        pvars->velocity = func_004FF150__pal(pvars->velocity, coll_normal);
        pvars->velocity = vu0_resize_at(&pvars->velocity, length_of(pvars->velocity) * 0.76f);
    }
    pvars->velocity = func_L01_005A3878(moby, pvars->velocity, pvars->gravity * 0.00040000002f);
}
