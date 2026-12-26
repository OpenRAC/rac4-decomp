#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* On a moby's first update, sets up its private data and state 1 and returns 1; otherwise
   returns 0. */
s32 target_group_trigger_init(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0xAC);
    if (*(u8 *)(moby + 0x20) != 0)
        return 0;
    *(s32 *)(pvars + 0x58) = 8;
    *(f32 *)(pvars + 0x54) = 3.0f;
    *(u8 *)(pvars + 0x50) = 0;
    *(u8 *)(moby + 0x30) = 0xFF;
    *(u16 *)(moby + 0x36) |= 0x10;
    moby_set_state((Obj *)moby, 1, -1);
    return 1;
}
