/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"

/* Map indices 0 through 10 to the retail halfword values. */
s16 mp_map_level_by_index(int arg0)
{
    switch (arg0) {
    case 0: return 41;
    case 1: return 42;
    case 2: return 44;
    case 3: return 45;
    case 4: return 46;
    case 5: return 47;
    case 6: return 48;
    case 7: return 50;
    case 8: return 51;
    case 9: return 53;
    case 10: return 54;
    default: return -1;
    }
}
