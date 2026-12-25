#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct T2 { char _p0[0x50]; s32 f50; char _p54[0x9C - 0x54]; s32 f9C; } T2;
typedef struct T1 { char _p0[0xAC]; T2 *fAC; } T1;

extern void moby_jump_sync_anim(void *, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);
extern void func_L01_00591C70(void *, s32);

/* Action handler like the one for the other action: event 0 sets bit 0x80 of pvars +0x50, event
   1 updates, event 4 clears the bit and pvars +0x9C, calls func_L01_00591C70 with 5 and
   `moby_set_state` with 2. */
s32 func_L01_0045C1E0(T1 *moby, s32 event) {
    T2 *pvars = moby->fAC;
    switch (event) {
    case 0:
        pvars->f50 |= 0x80;
        break;
    case 1:
        moby_jump_sync_anim(moby, 10.0f, 18.5f, 22.0f);
        break;
    case 4:
        pvars->f50 &= ~0x80;
        pvars->f9C = 0;
        func_L01_00591C70(moby, 5);
        moby_set_state(moby, 2, 2);
        break;
    }
    return 1;
}
