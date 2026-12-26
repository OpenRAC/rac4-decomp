#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s64 f8;
} Record;

extern void libc_memcpy(u8 *, u8 *, s32);
extern s32 libc_printf(const char *fmt,...);
extern void flush_cache(s32);
extern s32 sce_sif_call_rpc(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);
extern s32 sce_sif_check_stat_rpc(void *p);
extern s32 snd_dispatch_callbacks(void);
extern void snd_prepare_reply_buffer(u8 *arg0, s32 arg1);
extern void snd_commit_queued_command(void);

extern char str_989snd_c_rpc_collision[];
extern char str_989snd_error_command_too_large[];
extern char str_snd_send_iopcommand_no_wait_buffer[];
extern char str_snd_send_iopcommand_no_wait_continuing[];
extern s32 snd_command_buffer_primary[], snd_command_buffer_secondary[];
extern Record D_001BF700[], D_001C0700[];
extern u8 snd_rpc_client[];
extern u8 snd_rpc_reply_buffer[];

u32 *snd_reply_buffer = 0;
s32 *snd_command_buffers[2] = { snd_command_buffer_primary, snd_command_buffer_secondary };
s32 snd_command_buffer_free_bytes[2] = { 0xFFC, 0xFFC };
Record *snd_command_callback_tables[2] = { D_001BF700, D_001C0700 };
s32 snd_command_buffer_index = 0;
s32 snd_command_send_blocked = 0;
s32 snd_error_messages_muted = 0;

/* Appends a message (id, size, payload) to the active send buffer, waiting for `snd_command_buffer_free_bytes`; with nothing queued it sends an empty request instead. */
void snd_queue_command(s32 id, s32 size, void *data, s32 value, s64 extra) {
    s32 restore = 0;
    s32 len;
    s32 waits;
    s32 i;
    u8 *p;

    if (!snd_command_send_blocked && !snd_reply_buffer && !size && !value) {
        snd_prepare_reply_buffer(snd_rpc_reply_buffer, 1);
        while (sce_sif_check_stat_rpc(snd_rpc_client) != 0) {
            if (!snd_error_messages_muted)
                libc_printf(str_989snd_c_rpc_collision);
            snd_dispatch_callbacks();
            flush_cache(0);
        }
        sce_sif_call_rpc(snd_rpc_client, id, 1, 0, 0, snd_rpc_reply_buffer, 0xC, 0, 0);
        return;
    }
    len = size + 4;
    waits = 0;
    if (len & 3)
        len += 4 - len % 4;
    if (len > 0x200) {
        libc_printf(str_989snd_error_command_too_large);
        for (;;) {}
    }
    while (*snd_command_buffers[snd_command_buffer_index] == 0x100 || snd_command_buffer_free_bytes[snd_command_buffer_index] < len) {
        if (snd_command_send_blocked) {
            snd_command_send_blocked = 0;
            restore = 1;
        }
        snd_dispatch_callbacks();
        if (waits == 1 && !snd_error_messages_muted)
            libc_printf(str_snd_send_iopcommand_no_wait_buffer, snd_command_buffer_index, *snd_command_buffers[snd_command_buffer_index]);
        waits++;
    }
    if (waits && !snd_error_messages_muted)
        libc_printf(str_snd_send_iopcommand_no_wait_continuing, waits);
    if (restore)
        snd_command_send_blocked = 1;
    p = (u8 *)snd_command_buffers[snd_command_buffer_index] - (snd_command_buffer_free_bytes[snd_command_buffer_index] - 0x1000);
    *(s16 *)p = id;
    p += 2;
    *(s16 *)p = size;
    p += 2;
    if (id != 0x68) {
        for (i = 0; i < size; i++)
            p[i] = ((u8 *)data)[i];
    } else {
        for (i = 0; i < 0xC; i++)
            p[i] = ((u8 *)data)[i];
        libc_memcpy(p + 0xC, *(u8 **)((u8 *)data + 0xC), *(s32 *)((u8 *)data + 8));
    }
    snd_command_buffer_free_bytes[snd_command_buffer_index] -= len;
    *(s32 *)(*snd_command_buffers[snd_command_buffer_index] * 16 + (s32)snd_command_callback_tables[snd_command_buffer_index]) = value;
    snd_command_callback_tables[snd_command_buffer_index][*snd_command_buffers[snd_command_buffer_index]].f8 = extra;
    snd_commit_queued_command();
}
