/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012F860 (NTSC-U func_0012F860, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
typedef struct {
    int cmd;
    int port;
    int slot;
    int mode;
    int lock;
    int result;
    u8 pad18[0x80 - 0x18];
} PadRequest;
extern PadRequest pad_rpc_buffer;
extern u8 pad_rpc_client[];
extern void sce_pad_set_req_state(int arg0, int arg1, int n);

/* Asks the IOP to set a controller's main mode and lock state (request 6), marking the slot busy
   when accepted. Returns the server's result. */
int pad_set_main_mode(int port, int slot, int mode, int lock)
{
    PadRequest *p;
    int result;

    p = &pad_rpc_buffer;
    p->mode = mode;
    p->lock = lock;
    pad_rpc_buffer.cmd = 6;
    p->port = port;
    p->slot = slot;
    if (sce_sif_call_rpc(pad_rpc_client, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0) {
        return 0;
    }
    result = p->result;
    if (result == 1) {
        sce_pad_set_req_state(port, slot, 2);
        result = p->result;
    }
    return result;
}
