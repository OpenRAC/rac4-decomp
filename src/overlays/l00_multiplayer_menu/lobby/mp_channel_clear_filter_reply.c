#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session;
/* Reply callback for clearing the channel filter: clears its wait flag and saves the status. */
void mp_channel_clear_filter_reply(void *reply) {
    void *channels;

    channels = (*(void **)((u8 *)mp_session + 0x60));
    (*(s8 *)((u8 *)(channels) + 0xEC)) = 0;
    (*(s32 *)((u8 *)(channels) + 0xF0)) = (s32) (*(s32 *)((u8 *)(reply) + 0x18));
}
