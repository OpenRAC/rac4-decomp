#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x225];
    u8 parts;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

/* Counts the parts of a moby: the bits set among the lower six of its mask. */
s32 turret_count_parts(Moby *moby) {
    s32 count = 0;
    s32 i;
    u8 parts = moby->vars->parts;

    for (i = 0; i < 6; i++) {
        s32 bit = 1 << i;

        if (parts & bit) {
            count++;
        }
    }
    return count;
}
