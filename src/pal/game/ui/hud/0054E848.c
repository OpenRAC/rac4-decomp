#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[0x70];
    f32 scale;
} Moby;

extern void func_0046DF48(void);
extern void func_0046DF88(s32, s32, s32, s32);
extern Moby *func_0046DFE8(s32, s32, vu0_q *);
extern void func_0046F008(Moby *);
extern void func_0046F6B8(Moby *);
extern void moby_update_bounds(Moby *);
extern u8 D_00171E6B[];

/* Sets up the view and puts the model into it, a little higher on a wide screen. */
void func_0054E848(void) {
    vu0_q place, xy;
    Moby *moby;

    func_0046DF48();
    func_0046DF88(0xC8, 0x1F4, 0, 0x1BF);
    xy = vu0_pair_const_q(0xC0000000, 0x3EB851EC);
    place = pcpyld_asm(vu0_pair_const_q(0xBF4CCCCD, 0), xy);
    if (D_00171E6B[0] != 0) {
        place = pcpyld_asm(vu0_pair_const_q(0xBF1EB852, 0), xy);
    }
    moby = func_0046DFE8(0, 0x255D, &place);
    moby->scale *= 0.35f;
    func_0046F008(moby);
    func_0046F6B8(moby);
    moby_update_bounds(moby);
}
