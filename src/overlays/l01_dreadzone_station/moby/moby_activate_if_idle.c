#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* If the moby is in state 0, moves it to state 1 and returns 1; otherwise returns 0. */
s32 moby_activate_if_idle(Obj *moby)
{
    if (((u8 *)moby)[0x20] != 0)
        return 0;
    moby_set_state(moby, 1, -1);
    return 1;
}
