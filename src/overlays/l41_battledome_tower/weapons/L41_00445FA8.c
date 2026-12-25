#include "common.h"

/* Maps a mod index 0 to 3 to the mod numbers 1, 3, 7 and 5; returns 0 for other values. */
s32 func_L41_00445FA8(s32 index)
{
    switch (index) {
    case 0:
        return 1;
    case 1:
        return 3;
    case 2:
        return 7;
    case 3:
        return 5;
    }
    return 0;
}
