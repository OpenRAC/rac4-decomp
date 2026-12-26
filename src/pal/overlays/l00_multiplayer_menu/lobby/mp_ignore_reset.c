#include "common.h"
#include "names/pal/levels.h"

void mp_ignore_clear_queues(s32 object, u8 *arg1);

/* Resets the ignore list's state and empties both of its queues. */
void mp_ignore_reset(void *ignore) {
    (*(s32 *)((s8 *)(ignore) + (4))) = -1;
    (*(s8 *)((s8 *)(ignore) + (8))) = 0;
    (*(s32 *)((s8 *)(ignore) + (0xC))) = -1;
    (*(s32 *)((s8 *)(ignore) + (0x10))) = -1;
    (*(s8 *)((s8 *)(ignore) + (0x1C))) = 0;
    (*(s8 *)((s8 *)(ignore) + (0x24))) = 0;
    mp_ignore_clear_queues((*(s32 *)((s8 *)(ignore) + (0x48))), (u8 *)ignore + 0x30);
}
