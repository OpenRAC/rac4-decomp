/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void func_00127438(void *, void *);
extern void kprintf(char *fmt, ...);
extern s32 sce_sif_call_rpc();
extern s32 ez_net_ctl_wait_event_to(s32 arg0);
extern char D_001941B0[];
extern char D_00194200[];
extern char D_00194218[];
extern char D_00194268[];
extern char D_00194290[];
extern s32 D_1AD200;
extern char D_1AD380[];
extern s32 D_1AD3AC;

/* Writes back the 0x1340-byte, 64-byte-aligned property block, hands its address to the control
   service (command 1) and waits for the reply to settle below 2. Returns a negative value when
   the service is not ready or the block is misaligned. */
s32 ez_net_ctl_set_properties(s32 properties) {
    s32 *reply;
    s32 request_result;
    s32 event_status;

    reply = &D_1AD200;
    if (D_1AD3AC == 0) {
        kprintf(D_001941B0, D_00194200);
        kprintf(D_00194218);
        return -1;
    }
    if (properties & 0x3F) {
        kprintf(D_001941B0, D_00194200);
        kprintf(D_00194268, properties, 0x40);
        return -0x16;
    }
    func_00127438((void *)properties, (void *)(properties + 0x133F));
    *reply = properties;
    sce_sif_call_rpc(D_1AD380, 1, 0, reply, 4, reply, 4, 0, 0);
    request_result = *reply;
    kprintf(D_001941B0, D_00194200);
    kprintf(D_00194290, request_result);
    do {
        event_status = ez_net_ctl_wait_event_to(0x7D0);
    } while (event_status >= 2);
    return event_status;
}
