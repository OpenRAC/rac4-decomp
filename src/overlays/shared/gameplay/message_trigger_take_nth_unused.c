#include "common.h"
#include "names/levels.h"

extern void message_trigger_reset_used(void *);
extern s32 message_trigger_is_exhausted(void *);

// Find the n-th free set slot of the linked +0xAC object; optionally claim it, return its value and id.
void message_trigger_take_nth_unused(u8 *moby, s32 n, s32 mark_used, s32 *out_message, s32 *out_id) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s16 *ids = (s16 *)(pvars + 0x84);
    s32 *slots = (s32 *)(pvars + 0x50);
    u8 *used = pvars + 0x8C;
    s32 i;
    for (i = 0; i < 4; i++, ids++, slots++, used++) {
        if (*slots != -1 && *used == 0) {
            if (n == 0) {
                if (mark_used != 0) {
                    *used = 1;
                    if (message_trigger_is_exhausted(moby) != 0) message_trigger_reset_used(moby);
                }
                *out_message = *slots;
                *out_id = *ids;
                return;
            }
            n--;
        }
    }
    *out_message = -1;
    *out_id = -1;
}
