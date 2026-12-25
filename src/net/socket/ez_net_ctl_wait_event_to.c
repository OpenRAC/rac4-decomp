/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 sce_sif_call_rpc();
extern void kprintf(char *, ...);
extern char D_001941B0[];
extern char D_00194330[];
extern char D_00194218[];
extern char D_00194290[];
extern s32 D_001AD3AC;
extern s32 D_001AD380;
extern s32 D_001AD200;
/* Waits for a network control event (command 4) with the given timeout, probably in
   milliseconds, logging any result other than -1. Returns the service result, or -1 when the
   service is not ready. */
s32 ez_net_ctl_wait_event_to(s32 timeout) {
    s32 *reply = &D_001AD200;
    if (D_001AD3AC == 0) {
        kprintf(D_001941B0, D_00194330);
        kprintf(D_00194218);
        return -1;
    }
    *reply = timeout;
    sce_sif_call_rpc(&D_001AD380, 4, 0, reply, 4, reply, 4, 0, 0);
    if (*reply != -1) {
        kprintf(D_001941B0, D_00194330);
        kprintf(D_00194290, *reply);
    }
    return *reply;
}
