#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 anim_layer_used_flags[];
extern void *anim_layer_owners[];
extern char anim_layer_pool[];

/* Returns a free one of 32 animation layer records and notes the object as its owner; 0 if the
   object is not eligible or none is free. */
void *anim_layer_alloc(u8 *moby)
{
    s32 i;
    if (!moby[0x31] || (moby[0x20] & 0x80))
        return 0;
    for (i = 0; i < 32; i++) {
        u8 *used = anim_layer_used_flags + i;
        if (!*used) {
            *used = 1;
            anim_layer_owners[i] = moby;
            return anim_layer_pool + (i << 5);
        }
    }
    return 0;
}
