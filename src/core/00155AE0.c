/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    s32 sequence;
    void *packets;
    s32 capacity;
    s32 reserved0C;
    s32 reserved10;
} RingPoolState;
extern s32 D_0016FC40;
extern RingPoolState D_001BB840;
extern u8 D_001BB040[];
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void func_00129918();
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern s32 sif_get_sreg(s32);
extern void func_0012EC70();
extern void func_00155CE8();
extern void func_00155BC8(s32 mode);

/* ring_rpc_initialize: Set up the uncached packet pool once. Register reply handler 0x18 and send
 * request 1. Wait for service readiness before installing reset handler 0x14. The mode argument
 * is unused. */
void func_00155AE0(s32 mode) {
    s32 *packet;

    if (D_0016FC40 != 0) {
        return;
    }
    D_0016FC40 = 1;
    disable_interrupts();
    /* Use the uncached alias for the 32 shared packets. */
    D_001BB840.packets = (void *)((u32)D_001BB040 | 0x20000000);
    D_001BB840.capacity = 32;
    D_001BB840.sequence = 1;
    D_001BB840.reserved0C = 0;
    D_001BB840.reserved10 = 0;
    func_00129918(0x80000018, func_00155CE8, &D_001BB840);
    enable_interrupts();
    packet = (s32 *)(D_001BB040 + 64);
    packet[4] = 1;
    packet[5] = 1;
    sceSifSendCmd(0x80000001, (s32)packet, 24, 0, 0, 0);
    while (sif_get_sreg(1) == 0) {
    }
    func_0012EC70(0x80000014, func_00155BC8, 0);
}
