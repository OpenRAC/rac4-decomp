#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 when the moby's byte at 0x69 is 10 and its state is 37, else 0. */
s64 hover_drone_is_destroyed(int arg0)
{
    s64 result;
    int matches;

    result = 0;
    if (*(u8 *)((u8 *)arg0 + 0x69) == 0x0A) {
        matches = *(u8 *)((u8 *)arg0 + 0x20) == 0x25;
        result = matches;
    }
    return result;
}
