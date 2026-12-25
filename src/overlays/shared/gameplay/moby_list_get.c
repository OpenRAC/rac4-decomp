#include "common.h"
#include "names/levels.h"
/* Returns entry i of a moby list, or 0 when i is out of range. */
s32 moby_list_get(u8 *list, s32 i) {
    if (i < 0 || i >= *(s32 *)(list + 0x40)) return 0;
    return *(s32 *)(list + (i << 2));
}
