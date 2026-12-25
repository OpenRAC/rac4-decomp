#include "common.h"

/* Returns 1 when the moby is in mode 5 and state 11, probably the flying enemy's destroyed
   state. */
s64 func_L01_004AFA58(int moby)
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
