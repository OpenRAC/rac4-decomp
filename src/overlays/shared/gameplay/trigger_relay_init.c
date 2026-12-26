#include "common.h"
#include "names/game.h"
#include "names/levels.h"

struct Obj;
extern void moby_set_state(struct Obj *object, u8 state, s32 type);

/* On the first call (state 0) keeps the object always updated, clears the done flag at pvars
   +0x48 and puts it in state 1; returns 1 then, else 0. */
s32 trigger_relay_init(u8 *moby)
{
    s32 result;
    u8 *pvars = *(u8 **)(moby + 0xAC);

    if (moby[0x20] == 0) {
        moby[0x30] = 0xFF;
        *(u32 *)(pvars + 0x48) = 0;
        moby_set_state((struct Obj *)moby, 1, -1);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
