/* cflags: -O2 -G8 -Wuninitialized */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/gameplay/L00_0077FB48.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern s32 D_004EEB68[];

/* Read a table entry only when the unsigned index is in range. */
s32 func_L00_0077A768(u32 index)
{
    if (index < 9) {
        return D_004EEB68[index];
    }
    return 0;
}
