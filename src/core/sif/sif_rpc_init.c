/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 pid;
    void *packets;
    s32 packet_count;
    s32 unk0C;
    s32 unk10;
    void *data_packets;
    s32 data_packet_count;
    void *clients;
    s32 client_count;
    s32 data_packet_index;
} SifRpcData;
extern s32 sif_rpc_initialized[];
extern u8 sif_rpc_packet_buffer[];
extern u8 sif_rpc_data_packet_buffer[];
extern u8 sif_rpc_client_packet_buffer[];
extern SifRpcData sif_rpc_packet_pool;
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern u32 sif_get_reg(u32);
extern s32 sif_set_reg(u32, s32);
extern s32 sif_get_sreg(s32);
extern void sif_cmd_init(void);
extern void sif_register_handler(u32, void (*)(), void *);
extern s32 sceSifSendCmd(u32, void *, s32, s32, s32, s32);
extern void rpc_complete();
extern void sif_rpc_rdata_handler();
extern void sif_rpc_bind_handler();
extern void sif_rpc_request_call();

/* Set up the SIF RPC layer once: reset its packet, data and client tables (32 entries each,
 * uncached), register its four command handlers, and wait for the IOP's side to be ready. */
void sif_rpc_init(s32 mode) {
    s32 *packet;

    disable_interrupts();
    if (sif_rpc_initialized[0]) {
        enable_interrupts();
        return;
    }
    sif_rpc_initialized[0] = 1;
    enable_interrupts();
    sif_cmd_init();
    disable_interrupts();
    sif_rpc_packet_pool.packets = (void *)((u32)sif_rpc_packet_buffer | 0x20000000);
    sif_rpc_packet_pool.packet_count = 32;
    sif_rpc_packet_pool.unk0C = 0;
    sif_rpc_packet_pool.unk10 = 0;
    sif_rpc_packet_pool.data_packets = (void *)((u32)sif_rpc_data_packet_buffer | 0x20000000);
    sif_rpc_packet_pool.data_packet_count = 32;
    sif_rpc_packet_pool.clients = (void *)((u32)sif_rpc_client_packet_buffer | 0x20000000);
    sif_rpc_packet_pool.client_count = 32;
    sif_rpc_packet_pool.data_packet_index = 0;
    sif_rpc_packet_pool.pid = 1;
    sif_register_handler(0x80000008, rpc_complete, &sif_rpc_packet_pool);
    sif_register_handler(0x80000009, sif_rpc_bind_handler, &sif_rpc_packet_pool);
    sif_register_handler(0x8000000A, sif_rpc_request_call, &sif_rpc_packet_pool);
    sif_register_handler(0x8000000C, sif_rpc_rdata_handler, &sif_rpc_packet_pool);
    enable_interrupts();
    if (sif_get_reg(0x80000002)) {
        return;
    }
    packet = (s32 *)(sif_rpc_packet_buffer + 64);
    packet[3] = 1;
    sceSifSendCmd(0x80000002, packet, 16, 0, 0, 0);
    while (sif_get_sreg(0) == 0) {
    }
    sif_set_reg(0x80000002, 1);
}
