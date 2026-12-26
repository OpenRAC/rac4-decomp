/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x34];
    s32 owner;
} Vars;

typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    Vars *vars;
} Moby;

/* Returns the colour block of a moby with flag 0x20, else 0. */
s32 moby_get_tint_vars(Moby *moby) {
    Vars *vars;

    if (moby == 0 || (vars = moby->vars) == 0) {
        return 0;
    }
    if (moby->flags & 0x20) {
        return vars->owner;
    }
    return 0;
}
