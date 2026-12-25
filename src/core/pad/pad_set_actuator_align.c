/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012F9E0 (NTSC-U func_0012F9E0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 cmd;
    s32 f4;
    s32 f8;
    u8 fC[8];
    s32 f14;
    u8 pad18[0x80 - 0x18];
} PadRequest;

extern PadRequest D_001AF200;
extern u8 D_001AEFC0[];
extern s32 sce_sif_call_rpc();
extern s32 func_0013BB18(s32, s32, s32);

/* Asks the IOP to set a controller's six-byte actuator alignment (request 8), marking the slot
   busy when accepted. Returns the server's result. */
s32 pad_set_actuator_align(s32 port, s32 slot, u8 *alignment)
{
    s32 i;
    PadRequest *request = &D_001AF200;

    request->cmd = 8;
    request->f4 = port;
    request->f8 = slot;
    for (i = 0; i < 6; i++) {
        request->fC[i] = alignment[i];
    }
    if (sce_sif_call_rpc(D_001AEFC0, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (request->f14 == 1) {
        func_0013BB18(port, slot, 2);
    }
    return request->f14;
}
