#include "common.h"
#include "names/game.h"
#include "names/levels.h"

struct Obj;
extern void moby_set_state(struct Obj *object, u8 state, s32 type);

/* If the given hero holds the claim, sets state 7 from 3 or 6 or state 1 from 2, clears the
   claim and returns 1. */
s32 turret_release_claim(u8 *moby, s64 hero)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 moby_state;

    if ((s64) * (s32 *)(vars + 0x144) != hero) {
        return 0;
    }
    moby_state = moby[0x20];
    if (moby_state == 3 || moby_state == 6) {
        moby_set_state((struct Obj *)moby, 7, -1);
    } else if (moby_state == 2) {
        moby_set_state((struct Obj *)moby, 1, -1);
    }
    *(s32 *)(vars + 0x144) = 0;
    return 1;
}
