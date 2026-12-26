#include "common.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x1D7];
    u8 firstFlag;
    u8 pad1D8[5];
    u8 secondFlag;
} ShipVars;

typedef struct {
    u8 pad00[0xAC];
    ShipVars *vars;
} ShipMoby;

extern s32 is_multiplayer;

/* Returns 1 when `is_multiplayer` is 1; otherwise returns 1 only when both the bytes at +0x1D7 and
   +0x1DD of the private data are clear. */
s32 hover_ship_can_exit(ShipMoby *moby)
{
    ShipVars *context;
    if (is_multiplayer == 1) {
        return 1;
    }
    context = moby->vars;
    if (context->firstFlag != 0) {
        return 0;
    }
    if (context->secondFlag != 0) {
        return 0;
    }
    return 1;
}
