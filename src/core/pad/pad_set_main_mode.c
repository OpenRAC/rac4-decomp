/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012F860 (NTSC-U func_0012F860, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 sce_sif_call_rpc();
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    u8 pad18[0x80 - 0x18];
} PadRequest;
extern PadRequest D_001AF200;
extern u8 D_001AEFC0[];
extern void func_0013BB18(int arg0, int arg1, int n);

/* Asks the IOP to set a controller's main mode and lock state (request 6), marking the slot busy
   when accepted. Returns the server's result. */
int pad_set_main_mode(int port, int slot, int mode, int lock)
{
    PadRequest *p;
    int result;

    p = &D_001AF200;
    p->fC = mode;
    p->f10 = lock;
    D_001AF200.f0 = 6;
    p->f4 = port;
    p->f8 = slot;
    if (sce_sif_call_rpc(D_001AEFC0, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0) {
        return 0;
    }
    result = p->f14;
    if (result == 1) {
        func_0013BB18(port, slot, 2);
        result = p->f14;
    }
    return result;
}
