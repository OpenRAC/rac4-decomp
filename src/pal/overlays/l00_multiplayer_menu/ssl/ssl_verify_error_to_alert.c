#include "common.h"
#include "names/pal/levels.h"

/* Map a type id (2..50) to a value; 0x2E for unknown ids. */
s32 ssl_verify_error_to_alert(s64 type) {
    switch (type) {
    case 2:
    case 3:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        return 0x30;
    case 4:
    case 5:
    case 6:
    case 9:
    case 11:
    case 13:
    case 14:
    case 15:
    case 16:
        return 0x2A;
    case 7:
    case 8:
        return 0x33;
    case 10:
    case 12:
        return 0x2D;
    case 23:
        return 0x2C;
    case 17:
        return 0x50;
    case 50:
        return 0x28;
    default:
        return 0x2E;
    }
}
