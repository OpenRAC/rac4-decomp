#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* Resets a team barrier: in states 3 and 4 clears its sound and team, and returns it to state 1
   when its mode bit 0 is set. */
void team_barrier_reset(Obj *moby)
{
    u8 *bytes = (u8 *)moby;
    u8 *vars = *(u8 **)(bytes + 0xAC);
    u32 flags;

    if (vars == 0)
        return;
    if ((u32)(bytes[0x20] - 3) < 2) {
        *(s32 *)(vars + 0x10) = -1;
        *(s32 *)(vars + 0x1C) = 10;
        *(s32 *)(vars + 0x3C) = 0;
    }
    flags = *(u16 *)(bytes + 0x34);
    if (flags & 1) {
        u8 current = bytes[0x20];
        *(u16 *)(bytes + 0x34) = flags & 0xFFBE;
        if (current != 1)
            moby_set_state(moby, 1, -1);
    }
}
