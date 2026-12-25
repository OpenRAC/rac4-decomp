#include "common.h"
#include "names/game.h"

extern u8 D_00266F00[];
extern void *D_00266F40[];
extern char D_00266B00[];

/* Returns a free one of 32 animation layer records and notes the object as its owner; 0 if the
   object is not eligible or none is free. */
void *anim_layer_alloc(u8 *moby)
{
    s32 i;
    if (!moby[0x31] || (moby[0x20] & 0x80))
        return 0;
    for (i = 0; i < 32; i++) {
        u8 *used = D_00266F00 + i;
        if (!*used) {
            *used = 1;
            D_00266F40[i] = moby;
            return D_00266B00 + (i << 5);
        }
    }
    return 0;
}
