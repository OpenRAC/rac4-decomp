#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Obj Obj;
extern void moby_set_state(Obj *object, u8 state, s32 type);

/* In state 0, sets up the vehicle's pvars: maximum health (1000 when below 2), current health
   and a few settings, then moves it to state 1. Returns 1 when it did. */
s32 vehicle_health_init(u8 *moby)
{
    u8 *vars;
    if (*(u8 *)(moby + 0x20) != 0)
        return 0;
    vars = *(u8 **)(moby + 0xAC);
    *(u32 *)(moby + 0x98) = *(u32 *)(*(u8 **)(moby + 0x24) + 0x10);
    if (*(s32 *)(vars + 0x54) < 2) {
        *(s32 *)(vars + 0x54) = 1000;
        *(f32 *)(vars + 0x50) = (f32) * (s32 *)(vars + 0x54);
    }
    *(u8 *)(vars + 0x80) = 20;
    *(u8 *)(vars + 0x82) = 14;
    *(f32 *)(vars + 0x64) = 0.5f;
    *(u8 *)(vars + 0x86) = 0;
    moby_set_state((Obj *)moby, 1, -1);
    return 1;
}
