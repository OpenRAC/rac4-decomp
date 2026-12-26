#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void net_file_request_set_state(void *arg0, s32 arg1);

/* Handles a file list reply: passes each entry to the completion callback, or records an error
   and retries state 6; when the list has ended it calls the callback with no entry and resets
   the request. Restamps the timeout. */
void net_file_handle_list_reply(void *request, void *entry) {
    u8 *request_bytes = request;
    u8 *entry_bytes = entry;
    s32 result = *(s32 *)(entry_bytes + 0xAC);
    void (*callback)(s32, void *, s32, s32);
    s32 now;

    if (result == 1) {
        entry_bytes[0xC5] = 0x31;
    } else if (result == 0) {
        callback = *(void (**)(s32, void *, s32, s32))(request_bytes + 0xCC);
        if (callback != 0) {
            callback(*(s32 *)(request_bytes + 4), entry_bytes, *(s32 *)(request_bytes + 0x10), *(s32 *)(request_bytes + 0xD0));
        }
    } else {
        if (result == -0x3C4) {
            *(s32 *)(request_bytes + 0x10) = 0x29;
        } else {
            *(s32 *)(request_bytes + 0x10) = 0x28;
        }
        if (entry_bytes[0xC5] != 0) {
            if (*(s32 *)(request_bytes + 8) != 0) {
                net_file_request_set_state(request_bytes, 6);
            }
        }
    }
    if (*(s32 *)request_bytes == 0xC) {
        if (entry_bytes[0xC5] != 0) {
            callback = *(void (**)(s32, void *, s32, s32))(request_bytes + 0xCC);
            if (callback != 0) {
                callback(*(s32 *)(request_bytes + 4), 0, *(s32 *)(request_bytes + 0x10), *(s32 *)(request_bytes + 0xD0));
                *(void **)(request_bytes + 0xCC) = 0;
            }
            net_file_request_set_state(request_bytes, 0);
        }
    }
    now = func_0012FEB0(timer_get_ticks(), 0x24000);
    *(s32 *)(request_bytes + 0xC) = now;
}
