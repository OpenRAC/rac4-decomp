/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012F9E0 (NTSC-U func_0012F9E0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 cmd;
    s32 port;
    s32 slot;
    u8 alignment[8];
    s32 result;
    u8 pad18[0x80 - 0x18];
} PadRequest;

extern PadRequest pad_rpc_buffer;
extern u8 pad_rpc_client[];
extern s32 sce_sif_call_rpc();
extern s32 sce_pad_set_req_state(s32, s32, s32);

/* Asks the IOP to set a controller's six-byte actuator alignment (request 8), marking the slot
   busy when accepted. Returns the server's result. */
s32 pad_set_actuator_align(s32 port, s32 slot, u8 *alignment)
{
    s32 i;
    PadRequest *request = &pad_rpc_buffer;

    request->cmd = 8;
    request->port = port;
    request->slot = slot;
    for (i = 0; i < 6; i++) {
        request->alignment[i] = alignment[i];
    }
    if (sce_sif_call_rpc(pad_rpc_client, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (request->result == 1) {
        sce_pad_set_req_state(port, slot, 2);
    }
    return request->result;
}
