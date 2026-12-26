/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_00192460. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 pid;
    void *pkt_table;
    s32 pkt_table_len;
    s32 unk0C;
    s32 unk10;
} RingRpcData;

extern s32 ring_rpc_initialized;
extern RingRpcData ring_rpc_packet_pool;
extern u8 ring_rpc_packet_memory[];
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern void sif_register_handler();
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
extern s32 sif_get_sreg(s32);
extern void iop_register_reset_event();
extern void ring_rpc_handle_reply();
extern void ring_rpc_on_iop_reset(s32 mode);

void ring_rpc_initialize(s32 mode) {
    s32 *packet;

    if (ring_rpc_initialized != 0) {
        return;
    }
    ring_rpc_initialized = 1;
    disable_interrupts();
    ring_rpc_packet_pool.pkt_table = (void *)((u32)ring_rpc_packet_memory | 0x20000000);
    ring_rpc_packet_pool.pkt_table_len = 32;
    ring_rpc_packet_pool.pid = 1;
    ring_rpc_packet_pool.unk0C = 0;
    ring_rpc_packet_pool.unk10 = 0;
    sif_register_handler(0x80000018, ring_rpc_handle_reply, &ring_rpc_packet_pool);
    enable_interrupts();
    packet = (s32 *)(ring_rpc_packet_memory + 64);
    packet[4] = 1;
    packet[5] = 1;
    sceSifSendCmd(0x80000001, (s32)packet, 24, 0, 0, 0);
    while (sif_get_sreg(1) == 0) {
    }
    iop_register_reset_event(0x80000014, ring_rpc_on_iop_reset, 0);
}
