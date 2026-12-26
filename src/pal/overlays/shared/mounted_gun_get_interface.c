/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"
extern u8 D_003ABFA0[];
extern u8 D_003ABFC0[];

/* Returns a moby class's interface table for id 14 or 8 (probably) and stores its size in bytes,
   or returns 0 for other ids. */
u8 *mounted_gun_get_interface(s32 arg0, s32 id, s32 *size) {
    if (id == 8) goto block_3;
    if (id != 14) goto block_4;
    *size = 28;
    return D_003ABFA0;
block_3:
    *size = 36;
    return D_003ABFC0;
block_4:
    return 0;
}
