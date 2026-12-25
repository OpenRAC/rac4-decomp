#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x70];
    f32 scale;
} Moby;

extern void func_0046D668(void);
extern void func_0046D6A8(s32, s32, s32, s32);
extern Moby *func_0046D708(s32, s32, vu0_q *);
extern void func_0046E728(Moby *);
extern void moby_update_pose(Moby *);
extern void moby_update_bounds(Moby *);
extern u8 D_00171DEB[];

/* Sets up the view and puts the model into it, a little higher on a wide screen. */
void func_0054D2E0(void) {
    vu0_q place, xy;
    Moby *moby;

    func_0046D668();
    func_0046D6A8(0xC8, 0x1F4, 0, 0x190);
    xy = vu0_pair_const_q(0xC0000000, 0x3EB851EC);
    place = pcpyld_asm(vu0_pair_const_q(0xBF59999A, 0), xy);
    if (D_00171DEB[0] != 0) {
        place = pcpyld_asm(vu0_pair_const_q(0xBF333333, 0), xy);
    }
    moby = func_0046D708(0, 0x255D, &place);
    moby->scale *= 0.35f;
    func_0046E728(moby);
    moby_update_pose(moby);
    moby_update_bounds(moby);
}
