#include "common.h"

typedef struct {
    u8 pad000[0x2F1];
    u8 parts;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

/* Counts the parts that a moby still has: the bits set among the lower six of its mask. */
s32 func_L01_004EB0C8(Moby *moby) {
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
