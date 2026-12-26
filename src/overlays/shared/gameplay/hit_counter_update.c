#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* In state 0, sets up the counter: clears the count, makes the limit at least 1 and moves to
   state 1. */
void hit_counter_update(u8 *moby)
{
    s32 moby_state = *(u8 *)(moby + 0x20);
    u8 *vars = *(u8 **)(moby + 0xAC);
    if (moby_state == 0) {
        s32 limit;
        *(u8 *)(moby + 0x30) = 0xFF;
        *(s32 *)(vars + 4) = 0;
        limit = *(s32 *)(vars + 0);
        if (limit <= moby_state)
            limit = 1;
        *(s32 *)(vars + 0) = limit;
        moby_set_state((Obj *)moby, 1, -1);
    }
}
