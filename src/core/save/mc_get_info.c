/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012E400 (NTSC-U func_0012E400, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    s32 server;
} McRpcClient;

typedef struct {
    s32 f0;
    s32 port;
    s32 slot;
    s32 want_format;
    s32 want_free;
    s32 want_type;
    s32 f18;
    void *reply_buffer;
} McRequest;

extern McRpcClient mc_rpc_client;
extern McRequest mc_rpc_send_buffer;
extern u8 D_001ADD80[];
extern u8 mc_rpc_reply_buffer[];
extern s32 *mc_get_info_type_out;
extern s32 *mc_get_info_free_out;
extern s32 *mc_get_info_format_out;
extern s32 mc_semaphore;
extern s32 mc_current_command[];
extern s32 poll_sema(s32);
extern s32 signal_sema(s32);
extern void sif_write_back_dcache(void *, s32);
extern s32 sce_sif_call_rpc();
extern void mc_get_info_complete();

/* Sends memory card request 1 (get info) for a port and slot; each non-null output pointer asks
   for that value. Returns 0 once the request is sent, -100 if the server is not bound, -200 if
   another request holds the semaphore and -91 if the call fails. */
s32 mc_get_info(s32 port, s32 slot, s32 *type_out, s32 *free_out, s32 *format_out)
{
    if (mc_rpc_client.server == 0) {
        return -100;
    }
    if (poll_sema(mc_semaphore) < 0) {
        return -200;
    }
    mc_rpc_send_buffer.port = port;
    mc_rpc_send_buffer.slot = slot;
    mc_rpc_send_buffer.reply_buffer = D_001ADD80;
    if (type_out != 0) {
        mc_rpc_send_buffer.want_type = 1;
    } else {
        mc_rpc_send_buffer.want_type = 0;
    }
    if (free_out != 0) {
        mc_rpc_send_buffer.want_free = 1;
    } else {
        mc_rpc_send_buffer.want_free = 0;
    }
    if (format_out != 0) {
        mc_rpc_send_buffer.want_format = 1;
    } else {
        mc_rpc_send_buffer.want_format = 0;
    }
    mc_get_info_type_out = type_out;
    mc_get_info_free_out = free_out;
    mc_get_info_format_out = format_out;
    sif_write_back_dcache(D_001ADD80, 0xC0);
    if (sce_sif_call_rpc(&mc_rpc_client, 1, 1, &mc_rpc_send_buffer, 0x30, mc_rpc_reply_buffer, 4, mc_get_info_complete, D_001ADD80) != 0) {
        signal_sema(mc_semaphore);
        return -91;
    }
    mc_current_command[0] = 1;
    return 0;
}
