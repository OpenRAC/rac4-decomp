/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012FB68 (NTSC-U func_0012FB68, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* libpad: pad RPC command 10 for a port/slot, then follow-up when it answers 1; 2.9-ee-991111 */
typedef struct { s32 cmd; s32 port; s32 slot; s32 mask; s32 result; } PadRequest;

extern s32 sce_sif_call_rpc();
extern void sce_pad_set_req_state(s32, s32, s32);
extern PadRequest pad_rpc_buffer;
extern u8 pad_rpc_client[];

/* Sends pad request 10 with a button mask for a port and slot, marking the slot busy when
   accepted. Returns the server's result. */
s32 pad_set_button_mask(s32 port, s32 slot, s32 mask) {
    pad_rpc_buffer.cmd = 10;
    pad_rpc_buffer.port = port;
    pad_rpc_buffer.slot = slot;
    pad_rpc_buffer.mask = mask;
    if (sce_sif_call_rpc(pad_rpc_client, 1, 0, &pad_rpc_buffer, 0x80, &pad_rpc_buffer, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (pad_rpc_buffer.result == 1) {
        sce_pad_set_req_state(port, slot, 2);
    }
    return pad_rpc_buffer.result;
}
