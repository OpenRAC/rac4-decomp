#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 when the moby is in mode 5 and state 11, probably the flying enemy's destroyed
   state. */
s64 flying_enemy_is_destroyed(int moby)
{
    s64 result;
    int matches;

    result = 0;
    if (*(u8 *)((u8 *)moby + 0x69) == 5) {
        matches = *(u8 *)((u8 *)moby + 0x20) == 0xB;
        result = matches;
    }
    return result;
}
