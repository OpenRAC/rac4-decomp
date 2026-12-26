/* cflags: -O1 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern u8 moby_get_jump_state_pal(void *object);

/* Query the linked object's byte unless this state is in the excluded range. */
s32 flyer_post_update(void *object)
{
    if ((u32)(*(u8 *)((u8 *)object + 0x20) - 13) >= 3U) {
        moby_get_jump_state_pal(object);
    }
    return 0;
}
