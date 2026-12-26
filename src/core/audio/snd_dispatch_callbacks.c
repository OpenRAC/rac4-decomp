#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef void (*Callback)(u32, u64);
typedef struct {
    Callback callback;
    u64 data;
} CallbackEntry;
extern s32 snd_check_reply_buffer(void);
extern void dcache_invalidate_range(void *, s32 *);
extern void snd_send_command_buffer(void);
extern s32 snd_cd_sync(s32 arg0);
extern u32 snd_sync_reply_result[];
extern u32 snd_bank_load_result;
extern s32 snd_bank_load_result_end;
u32 *snd_reply_buffer = 0;
void (*snd_cd_callback)(s32) = 0;
s32 snd_cd_read_pending = 0;
s32 snd_cd_read_done = 0;
s32 snd_async_request_pending = 0;
s32 *snd_command_buffers[2] = { 0, 0 };
CallbackEntry *snd_command_callback_tables[2] = { 0, 0 };
u32 *snd_command_reply_buffers[2] = { 0, 0 };
s32 snd_command_buffer_index = 0;
s32 snd_command_send_blocked = 0;
s32 snd_bank_load_pending = 0;
CallbackEntry snd_bank_load_callback __attribute__((section(".sdata"))) = { 0, 0 };
Callback snd_async_request_callback = 0;
u64 snd_async_request_data = 0;

/* Run the sound driver's callbacks: deliver the results of a finished send, the reply of an
 * asynchronous request and the end of a load, and send the next queued buffer. Return whether
 * a send or a request is still running. */
s32 snd_dispatch_callbacks(void) {
    if (snd_reply_buffer != 0 && snd_check_reply_buffer() != 0) {
        if (snd_async_request_pending != 0) {
            if (snd_async_request_callback != 0) {
                snd_async_request_callback(snd_sync_reply_result[0], snd_async_request_data);
            }
            snd_async_request_callback = 0;
            snd_async_request_pending = 0;
        } else {
            s32 slot = snd_command_buffer_index != 1;
            s32 i;

            for (i = 0; i < *snd_command_buffers[slot]; i++) {
                CallbackEntry *entry = (CallbackEntry *)((i << 4) + (s32)snd_command_callback_tables[slot]);

                if (entry->callback != 0) {
                    entry->callback(snd_command_reply_buffers[slot][i + 1], entry->data);
                }
            }
        }
    }
    if (snd_bank_load_pending != 0) {
        dcache_invalidate_range(&snd_bank_load_result, &snd_bank_load_result_end);
        if (snd_bank_load_result != 0xFFFFFFFF) {
            Callback callback = snd_bank_load_callback.callback;

            if (callback != 0) {
                u64 data = snd_bank_load_callback.data;

                snd_bank_load_callback.callback = 0;
                snd_bank_load_callback.data = 0;
                callback(snd_bank_load_result, data);
            }
            snd_bank_load_result = 0;
            snd_bank_load_pending = 0;
        }
    }
    if (snd_reply_buffer == 0) {
        if (*snd_command_buffers[snd_command_buffer_index] != 0 && snd_command_send_blocked == 0) {
            snd_send_command_buffer();
        }
    }
    if (snd_cd_read_pending != 0) {
        snd_cd_sync(1);
        if (snd_cd_read_done != 0) {
            snd_cd_read_pending = 0;
            snd_cd_read_done = 0;
            if (snd_cd_callback != 0) {
                snd_cd_callback(1);
            }
        }
    }
    return snd_reply_buffer != 0 || snd_bank_load_pending != 0;
}
