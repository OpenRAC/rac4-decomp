/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
/* Ported from rac3-decomp's func_0012E168 (src/boot_elf/core/12E050.c, GPL-3.0), the same code in both games. */

extern s32 poll_sema(s32);
extern s32 signal_sema(s32);
extern s32 sce_sif_call_rpc();
extern int signal_sema();
extern int poll_sema();
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern int mc_semaphore;
extern u8 mc_rpc_reply_buffer[];
extern s32 mc_semaphore;
extern s32 mc_current_command[];
extern void mc_rpc_end_callback();
extern s32 mc_current_command[];
extern s32 mc_semaphore;
extern u8 mc_rpc_reply_buffer[];
extern void mc_rpc_end_callback(void);
extern u8 mc_rpc_reply_buffer[];
extern s32 mc_semaphore;
typedef struct {
    u8 pad0[0x24];
    s32 server;
} McRpcClient;
typedef struct {
    s32 fd;
    u8 pad4[0xC - 4];
    s32 rest;
    u8 pad10[0x14 - 0x10];
    u32 head;
    u8 *tail;
    u8 pad1C[0x20 - 0x1C];
    u8 data[16];
} McWriteRequest;
extern McRpcClient mc_rpc_client;
extern McWriteRequest mc_rpc_send_buffer;
extern u8 mc_rpc_reply_buffer[];
extern s32 mc_semaphore;
extern s32 mc_current_command[];
extern void flush_cache(s32);
/* Sends memory card request 6 (write). Bytes before the first 16-byte boundary travel inside the
   request and the rest is read from the buffer by the server. Returns 0 once the request is
   sent, -100 if the server is not bound, -200 if another request holds the semaphore and -91 if
   the call fails. */
s32 mc_write(s32 fd, u8 *buffer, s32 size)
{
    u32 i;
    s32 head_bytes;
    if (mc_rpc_client.server == 0) {
        return -100;
    }
    if (poll_sema(mc_semaphore) < 0) {
        return -200;
    }
    mc_rpc_send_buffer.fd = fd;
    if (size < 0x11) {
        mc_rpc_send_buffer.head = size;
        mc_rpc_send_buffer.rest = 0;
        mc_rpc_send_buffer.tail = 0;
    } else {
        {
            u8 *p = buffer - 0x10;
            head_bytes = (u8 *)((u32)(buffer - 1) & ~0xF) - p;
        }
        mc_rpc_send_buffer.head = head_bytes;
        mc_rpc_send_buffer.rest = size - head_bytes;
        mc_rpc_send_buffer.tail = buffer + head_bytes;
    }
    for (i = 0; i < mc_rpc_send_buffer.head; i++) {
        mc_rpc_send_buffer.data[i] = buffer[i];
    }
    flush_cache(0);
    if (sce_sif_call_rpc(&mc_rpc_client, 6, 1, &mc_rpc_send_buffer, 0x30, mc_rpc_reply_buffer, 4, mc_rpc_end_callback, 0) != 0) {
        signal_sema(mc_semaphore);
        return -91;
    }
    mc_current_command[0] = 6;
    return 0;
}
