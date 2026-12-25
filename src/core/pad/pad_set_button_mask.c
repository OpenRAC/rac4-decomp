/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012FB68 (NTSC-U func_0012FB68, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* libpad: pad RPC command 10 for a port/slot, then follow-up when it answers 1; 2.9-ee-991111 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; } PadRequest;

extern s32 sce_sif_call_rpc();
extern void func_0013BB18(s32, s32, s32);
extern PadRequest D_001AF200;
extern u8 D_001AEFC0[];

/* Sends pad request 10 with a button mask for a port and slot, marking the slot busy when
   accepted. Returns the server's result. */
s32 pad_set_button_mask(s32 port, s32 slot, s32 mask) {
    D_001AF200.x0 = 10;
    D_001AF200.x4 = port;
    D_001AF200.x8 = slot;
    D_001AF200.xC = mask;
    if (sce_sif_call_rpc(D_001AEFC0, 1, 0, &D_001AF200, 0x80, &D_001AF200, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (D_001AF200.x10 == 1) {
        func_0013BB18(port, slot, 2);
    }
    return D_001AF200.x10;
}
