#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

u32 *snd_reply_buffer = 0;
s32 snd_error_messages_muted = 0;
extern s32 snd_command_buffer_primary[];
extern s32 snd_command_buffer_secondary[];
s32 *snd_command_buffers[2] = { snd_command_buffer_primary, snd_command_buffer_secondary };
s32 snd_command_buffer_index = 0;
s32 snd_command_send_blocked = 0;
extern u8 snd_sync_command_buffer[];
extern u8 snd_sync_command_external_data[];
extern s32 snd_rpc_reply_buffer[];
extern u8 snd_rpc_client[];
extern char str_989snd_error_cannot_send_external_command[];
extern char str_989snd_c_rpc_collision[];

extern s32 libc_printf(const char *fmt, ...);
extern void libc_memcpy(void *, void *, s32);
extern s32 snd_dispatch_callbacks(void);
extern void flush_cache(s32);
extern void snd_prepare_reply_buffer(void *, s32);
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 snd_check_reply_buffer(void);
extern void snd_send_command_buffer(void);

/* Sends one sound server command and waits for its reply, which it returns. Command 0x68 copies
   a 12-byte header and then appends the block it points to; queued commands are sent afterwards. */
s32 snd_send_sync_command(s32 cmd, s32 len, void *data) {
    s32 i;
    s32 result;

    if (cmd != 0x68) {
        for (i = 0; i < len; i++) snd_sync_command_buffer[i] = ((u8 *)data)[i];
    } else {
        if ((u32)(((s32 *)data)[2] + 0xC) > 0x200) {
            libc_printf(str_989snd_error_cannot_send_external_command);
            for (;;) ;
        }
        for (i = 0; i < 0xC; i++) snd_sync_command_buffer[i] = ((u8 *)data)[i];
        libc_memcpy(snd_sync_command_external_data, ((void **)data)[3], ((s32 *)data)[2]);
    }
    while (snd_reply_buffer != 0) {
        snd_dispatch_callbacks();
        flush_cache(0);
    }
    snd_prepare_reply_buffer(snd_rpc_reply_buffer, 1);
    while (sce_sif_check_stat_rpc(snd_rpc_client) != 0) {
        if (snd_error_messages_muted == 0) libc_printf(str_989snd_c_rpc_collision);
        snd_dispatch_callbacks();
        flush_cache(0);
    }
    if (len != 0) {
        sce_sif_call_rpc(snd_rpc_client, cmd, 1, snd_sync_command_buffer, len, snd_rpc_reply_buffer, 0xC, 0, 0);
    } else {
        sce_sif_call_rpc(snd_rpc_client, cmd, 1, 0, 0, snd_rpc_reply_buffer, 0xC, 0, 0);
    }
    do {} while (snd_check_reply_buffer() == 0);
    result = snd_rpc_reply_buffer[1];
    if (*snd_command_buffers[snd_command_buffer_index] != 0 && snd_command_send_blocked == 0) snd_send_command_buffer();
    return result;
}
