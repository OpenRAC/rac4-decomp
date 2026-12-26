#include "common.h"
#include "names/pal/levels.h"

// Maps a code from 0 to 100 to its group code; unknown codes give -1.
s32 ssl3_alert_code(u32 arg0)
{
    switch (arg0) {
    case 0:
        return 0;
    case 10:
        return 10;
    case 20:
    case 21:
    case 22:
        return 20;
    case 30:
        return 30;
    case 40:
    case 49:
    case 50:
    case 51:
    case 60:
    case 70:
    case 71:
    case 80:
    case 90:
        return 40;
    case 41:
        return 41;
    case 42:
    case 48:
        return 42;
    case 43:
        return 43;
    case 44:
        return 44;
    case 45:
        return 45;
    case 46:
        return 46;
    case 47:
        return 47;
    case 100:
        return -1;
    }
    return -1;
}
