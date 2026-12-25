/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct { u8 pad[0x10]; u32 flags; s32 self; s32 serial; } PacketHeader_122258;
typedef struct {
    u8 pad0[0x10];
    u32 flags;
    void *self;
    s32 serial;
    u8 pad1C[0x40 - 0x1C];
} RpcPacket_001221B0;
typedef struct {
    s32 nextId;
    RpcPacket_001221B0 *packets;
    s32 capacity;
} RpcPacketPool;
extern void sif_rpc_free_packet_core();
extern s32 func_00126BB0();
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
typedef struct {
    void *packet;
    s32 serial;
    s32 semaphore;
    u8 pad[0x8];
    s32 buffer;
    s32 globalPointer;
    void *callback;
    void *argument;
    s32 server;
} RpcClient_122810;
typedef struct {
    u8 pad[0x14];
    void *paddr;
    s32 serial;
    void *client;
    s32 function;
    s32 sendSize;
    s32 receive;
    s32 receiveSize;
    s32 replyMode;
    s32 server;
} CallPacket_122810;
typedef struct {
    s32 attr;
    s32 option;
    s32 initial;
    s32 maximum;
    s32 numWaitThreads;
    void *name;
} SemaphoreParams_122810;
extern u8 D_001A7AC0[];
extern char D_00193008[];
extern RpcPacket_001221B0 *get_available_rpc_packet_core(RpcPacketPool *);
extern void func_00129CE0(void *, s32);
extern s32 func_00126BA0(SemaphoreParams_122810 *);
extern s32 func_00126BB0(s32);
extern s32 func_00126BE0(s32);

/* sce_sif_call_rpc: Send function and sendSize bytes to the server bound to client. Supply
 * receive and receiveSize for the reply and an optional callback with argument. Return zero
 * or -1 for no packet, -2 for send failure or -3 for no semaphore. */
s32 sce_sif_call_rpc(RpcClient_122810 *client, s32 function, s32 mode, void *send, s32 sendSize, void *receive, s32 receiveSize,
                  void *callback, void *argument) {
    CallPacket_122810 *packet;
    SemaphoreParams_122810 semaphore;

    packet = get_available_rpc_packet_core(D_001A7AC0);
    if (packet == 0) {
        return -1;
    }
    client->argument = argument;
    client->serial = packet->serial;
    client->packet = packet;
    client->callback = callback;
    client->globalPointer = (s32)CpuGetGp();
    packet->function = function;
    packet->sendSize = sendSize;
    packet->receive = (s32)receive;
    packet->receiveSize = receiveSize;
    packet->paddr = packet;
    packet->client = client;
    packet->server = client->server;
    /* Mode bit 1 lets the caller handle cache synchronization. */
    if (!(mode & 2)) {
        if (send == receive) {
            func_00129CE0(send, sendSize < receiveSize ? receiveSize : sendSize);
        } else {
            if (sendSize > 0) {
                func_00129CE0(send, sendSize);
            }
            if (receiveSize > 0) {
                func_00129CE0(receive, receiveSize);
            }
        }
    }
    /* An asynchronous call only requests a completion packet when there is a callback. */
    if (mode & 1) {
        if (callback == 0) {
            packet->replyMode = 0;
        } else {
            packet->replyMode = 1;
        }
        client->semaphore = -1;
        if (sceSifSendCmd(0x8000000A, (s32)packet, 0x40, (s32)send, client->buffer, sendSize) != 0) {
            return 0;
        }
        sif_rpc_free_packet_core((PacketHeader_122258 *)packet);
        return -2;
    }
    semaphore.initial = 0;
    semaphore.option = 1;
    semaphore.name = D_00193008;
    client->semaphore = func_00126BA0(&semaphore);
    if (client->semaphore < 0) {
        sif_rpc_free_packet_core((PacketHeader_122258 *)packet);
        return -3;
    }
    packet->replyMode = 1;
    if (sceSifSendCmd(0x8000000A, (s32)packet, 0x40, (s32)send, client->buffer, sendSize) == 0) {
        func_00126BB0(client->semaphore);
        sif_rpc_free_packet_core((PacketHeader_122258 *)packet);
        return -2;
    }
    func_00126BE0(client->semaphore);
    func_00126BB0(client->semaphore);
    return 0;
}
