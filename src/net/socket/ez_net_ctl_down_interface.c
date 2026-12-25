/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 sce_sif_call_rpc();
extern void kprintf(char *, ...);
extern char D_001941B0[];
extern char D_00194300[];
extern char D_00194218[];
extern s32 D_001AD3AC;
extern s32 D_001AD380;
extern s32 D_001AD200;
/* Asks the control service to shut the interface down (command 6). Returns the service result,
   or -1 when the service is not ready. */
s32 ez_net_ctl_down_interface(void) {
    s32 *reply = &D_001AD200;
    if (D_001AD3AC == 0) {
        kprintf(D_001941B0, D_00194300);
        kprintf(D_00194218);
        return -1;
    }
    sce_sif_call_rpc(&D_001AD380, 6, 0, 0, 0, reply, 4, 0, 0);
    return *reply;
}
