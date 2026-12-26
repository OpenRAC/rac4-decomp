#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt, ...);
extern void flush_cache(s32);
extern s32 sce_sif_call_rpc();
extern s32 sce_sif_check_stat_rpc(void *p);
extern void snd_prepare_reply_buffer(u8 *arg0, s32 arg1, s32 *arg2);
extern u8 str_989snd_c_rpc_collision[];
extern u8 snd_rpc_client_short[];

s32 snd_command_buffer_index = 0;
s32 snd_error_messages_muted = 0;
s32 snd_command_buffers[2] = {0, 0};
s32 snd_command_reply_buffers[2] = {0, 0};
s32 snd_command_buffer_free_bytes[2] = {0, 0};

// Waits on the request slot at `snd_rpc_client_short`, then queues it and toggles which of the two slots is active.
void snd_send_command_buffer(void) {
    s32 *a2;
    u8 *a0;

    a0 = (u8 *)snd_command_reply_buffers[snd_command_buffer_index];
    a2 = (s32 *)snd_command_buffers[snd_command_buffer_index];
    snd_prepare_reply_buffer(a0, *a2, a2);
    while (sce_sif_check_stat_rpc(snd_rpc_client_short) != 0) {
        if (snd_error_messages_muted == 0) {
            libc_printf(str_989snd_c_rpc_collision);
        }
        flush_cache(0);
    }
    sce_sif_call_rpc(snd_rpc_client_short, 0x4D, 1, snd_command_buffers[snd_command_buffer_index], 0x1000 - snd_command_buffer_free_bytes[snd_command_buffer_index], snd_command_reply_buffers[snd_command_buffer_index], *(s32 *)snd_command_buffers[snd_command_buffer_index] * 4 + 8, 0, 0);
    snd_command_buffer_index = (snd_command_buffer_index ^ 1) != 0;
    *(s32 *)snd_command_buffers[snd_command_buffer_index] = 0;
    snd_command_buffer_free_bytes[snd_command_buffer_index] = 0xFFC;
}
