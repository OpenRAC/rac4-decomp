#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *moby_array;
extern u8 *moby_array_last;
extern u8 *mobys_of_class_135f[];

// Collect up to 16 entries (stride 0x100) whose s16 at 0xBC is 0x135F; zero the rest.
void mobys_collect_class_135f(void) {
    u8 *p;
    s32 i = 0;
    for (p = moby_array; p <= moby_array_last; p += 0x100) {
        if (*(s16 *)(p + 0xBC) == 0x135F) {
            mobys_of_class_135f[i++] = p;
            if (i >= 16) break;
        }
    }
    for (; i < 16; i++) mobys_of_class_135f[i] = 0;
}
