/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_slot_notify_event(void *, void *, s32, s32, s32);
// Passes a fixed status and duration to the callback helper.
s32 net_slot_notify_failure(void *object, void *state) {
    return net_slot_notify_event(object, state, -0x3C6, 0x12C, 0);
}
