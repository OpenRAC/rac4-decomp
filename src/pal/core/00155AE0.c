/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00192460. */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    s32 pid;
    void *pkt_table;
    s32 pkt_table_len;
    s32 unk0C;
    s32 unk10;
} RingRpcData;

extern s32 D_0016FCC0__pal;
extern RingRpcData D_001BB8C0;
extern u8 D_001BB0C0[];
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void func_00129918();
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern s32 sif_get_sreg(s32);
extern void func_0012EC70();
extern void func_00155CE8();
extern void func_00155BC8(s32 mode);

void func_00155AE0__pal(s32 mode) {
    s32 *packet;

    if (D_0016FCC0__pal != 0) {
        return;
    }
    D_0016FCC0__pal = 1;
    disable_interrupts();
    D_001BB8C0.pkt_table = (void *)((u32)D_001BB0C0 | 0x20000000);
    D_001BB8C0.pkt_table_len = 32;
    D_001BB8C0.pid = 1;
    D_001BB8C0.unk0C = 0;
    D_001BB8C0.unk10 = 0;
    func_00129918(0x80000018, func_00155CE8, &D_001BB8C0);
    enable_interrupts();
    packet = (s32 *)(D_001BB0C0 + 64);
    packet[4] = 1;
    packet[5] = 1;
    sceSifSendCmd(0x80000001, (s32)packet, 24, 0, 0, 0);
    while (sif_get_sreg(1) == 0) {
    }
    func_0012EC70(0x80000014, func_00155BC8, 0);
}
