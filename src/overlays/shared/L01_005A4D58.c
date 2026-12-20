/* cflags: @ee29 -O2 -G0 -Wuninitialized */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/L01_005A90D0.c, with the US names. */
#include "common.h"

typedef struct {
    s32 fields[4];
    s32 value;
    s32 reserved;
} Entry;
extern Entry D_003B7D50[];

s32 func_L01_005A4D58(s32 key)
{
    s32 i = 0;
    do {
        if (D_003B7D50[i].fields[1] == key) {
            return D_003B7D50[i].value;
        }
        i++;
    } while (i < 8);
    return 0;
}
