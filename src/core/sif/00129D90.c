/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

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
extern s32 D_0016469C[];
extern u8 D_001A62C0[];
extern u8 D_001A6AC0[];
extern u8 D_001A72C0[];
extern SifRpcData D_001A7AC0;
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern u32 func_00126FB0(u32);
extern s32 func_00126FA0(u32, s32);
extern s32 sif_get_sreg(s32);
extern void func_00129660(void);
extern void func_00129918(u32, void (*)(), void *);
extern s32 sceSifSendCmd(u32, void *, s32, s32, s32, s32);
extern void func_0012A090();
extern void sif_rpc_rdata_handler();
extern void func_0012A468();
extern void sif_rpc_request_call();

/* Set up the SIF RPC layer once: reset its packet, data and client tables (32 entries each,
 * uncached), register its four command handlers, and wait for the IOP's side to be ready. */
void func_00129D90(s32 mode) {
    s32 *packet;

    disable_interrupts();
    if (D_0016469C[0]) {
        enable_interrupts();
        return;
    }
    D_0016469C[0] = 1;
    enable_interrupts();
    func_00129660();
    disable_interrupts();
    D_001A7AC0.packets = (void *)((u32)D_001A62C0 | 0x20000000);
    D_001A7AC0.packet_count = 32;
    D_001A7AC0.unk0C = 0;
    D_001A7AC0.unk10 = 0;
    D_001A7AC0.data_packets = (void *)((u32)D_001A6AC0 | 0x20000000);
    D_001A7AC0.data_packet_count = 32;
    D_001A7AC0.clients = (void *)((u32)D_001A72C0 | 0x20000000);
    D_001A7AC0.client_count = 32;
    D_001A7AC0.data_packet_index = 0;
    D_001A7AC0.pid = 1;
    func_00129918(0x80000008, func_0012A090, &D_001A7AC0);
    func_00129918(0x80000009, func_0012A468, &D_001A7AC0);
    func_00129918(0x8000000A, sif_rpc_request_call, &D_001A7AC0);
    func_00129918(0x8000000C, sif_rpc_rdata_handler, &D_001A7AC0);
    enable_interrupts();
    if (func_00126FB0(0x80000002)) {
        return;
    }
    packet = (s32 *)(D_001A62C0 + 64);
    packet[3] = 1;
    sceSifSendCmd(0x80000002, packet, 16, 0, 0, 0);
    while (sif_get_sreg(0) == 0) {
    }
    func_00126FA0(0x80000002, 1);
}
