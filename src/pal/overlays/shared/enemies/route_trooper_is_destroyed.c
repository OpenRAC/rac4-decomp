#include "common.h"
#include "names/pal/levels.h"

/* Returns 1 when the moby is in mode 9 and state 26, probably the trooper's destroyed state. */
s64 route_trooper_is_destroyed(int arg0)
{
    s64 result;
    int matches;

    result = 0;
    if (*(u8 *)((u8 *)arg0 + 0x69) == 9) {
        matches = *(u8 *)((u8 *)arg0 + 0x20) == 0x1A;
        result = matches;
    }
    return result;
}
