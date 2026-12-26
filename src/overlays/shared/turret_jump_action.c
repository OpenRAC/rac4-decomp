#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct TurretVars { char _p0[0x50]; s32 flags; char _p54[0x9C - 0x54]; s32 f9C; } TurretVars;
typedef struct T1 { char _p0[0xAC]; TurretVars *fAC; } T1;

extern void moby_jump_sync_anim(void *, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Action handler: event 0 sets bit 0x80 of pvars +0x50, event 1 updates with `moby_jump_sync_anim`,
   event 4 clears the bit and pvars +0x9C and calls `moby_set_state` with 2. */
s32 turret_jump_action(T1 *moby, s32 event) {
    TurretVars *pvars = moby->fAC;
    switch (event) {
    case 0:
        pvars->flags |= 0x80;
        break;
    case 1:
        moby_jump_sync_anim(moby, 10.0f, 18.5f, 22.0f);
        break;
    case 4:
        pvars->f9C = 0;
        pvars->flags &= ~0x80;
        moby_set_state(moby, 2, 2);
        break;
    }
    return 1;
}
