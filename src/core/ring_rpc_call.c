/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x30];
    s32 capacity;
} RingRpcClient;
typedef struct {
    u8 pad0[0x10];
    u32 flags;
    void *self;
    s32 requestId;
    u8 pad1C[0x40 - 0x1C];
} RingPacketSlot;
typedef struct {
    s32 sequence;
    RingPacketSlot *packets;
    s32 capacity;
} RingPacketPool;
typedef struct { u8 pad[0x10]; u32 flags; s32 self; s32 requestId; } RingPacketHeader;
typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    void *option;
} RingLockConfig;
extern char str_mode_must_be_0_in_this[];
extern u8 ring_rpc_packet_pool[];
extern void kprintf(const char *, ...);
extern s32 create_sema(void *);
extern s32 wait_sema(s32);
extern s32 delete_sema(s32);
extern RingPacketSlot *get_available_rpc_packet(RingPacketPool *);
extern void sif_rpc_free_packet(RingPacketHeader *);
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);
typedef struct {
    s32 packet;
    s32 id;
    s32 replySemaphore;
    u8 padC[8];
    s32 destination;
    s32 gp;
    s32 callback;
    void *context;
    s32 server;
    s32 lock;
} RingCallClient;
typedef struct {
    u8 pad0[0x14];
    s32 self;
    s32 requestId;
    s32 client;
    s32 procedure;
    s32 sendBytes;
    s32 replyBuffer;
    s32 replyBytes;
    s32 requestReply;
    s32 server;
} RingCallPacket;
extern char str_send_buffer_addr_is_not_64[];
extern char str_sce_sif_mcall_rpc[];
extern char str_receive_buffer_addr_is_not_64[];
extern char str_sce_mrpc_call[];
extern void sif_write_back_dcache(void *, s32);

/* ring_rpc_call: Run procedure on client using sendBytes from send and replyBytes at recv. Save
 * callback end and its context. Return 0 or a negative error. Only mode zero passes validation. */
s32 ring_rpc_call(RingRpcClient *client, s32 procedure, s32 mode, void *send, s32 sendBytes, void *recv, s32 replyBytes,
                  void (*end)(void *), void *context) {
    RingCallClient *state = (RingCallClient *)client;
    RingLockConfig config;
    RingCallPacket *callPacket;
    s32 replySemaphore;

    if (mode != 0) {
        kprintf(str_mode_must_be_0_in_this);
        return -1;
    }
    wait_sema(state->lock);
    /* Both DMA buffers must be aligned to 64 bytes. */
    if ((u32)send & 0x3F) {
        kprintf(str_send_buffer_addr_is_not_64, str_sce_sif_mcall_rpc, send);
        return -1;
    }
    if ((u32)recv & 0x3F) {
        kprintf(str_receive_buffer_addr_is_not_64, str_sce_sif_mcall_rpc, recv);
        return -1;
    }
    callPacket = (RingCallPacket *)get_available_rpc_packet(ring_rpc_packet_pool);
    if (callPacket == 0) {
        return -1;
    }
    state->context = context;
    state->id = callPacket->requestId;
    state->packet = (s32)callPacket;
    state->callback = (s32)end;
    state->gp = (s32)CpuGetGp();
    callPacket->procedure = procedure;
    callPacket->self = (s32)callPacket;
    callPacket->sendBytes = sendBytes;
    callPacket->replyBuffer = (s32)recv;
    callPacket->replyBytes = replyBytes;
    callPacket->client = (s32)state;
    callPacket->server = state->server;
    if (send == recv) {
        sif_write_back_dcache(send, sendBytes < replyBytes ? replyBytes : sendBytes);
    } else {
        if (sendBytes > 0) {
            sif_write_back_dcache(send, sendBytes);
        }
        if (replyBytes > 0) {
            sif_write_back_dcache(recv, replyBytes);
        }
    }
    /* The earlier mode check makes this asynchronous path unreachable. */
    if (mode & 1) {
        if (end == 0) {
            callPacket->requestReply = 0;
        } else {
            callPacket->requestReply = 1;
        }
        state->replySemaphore = -1;
        if (sceSifSendCmd(0x8000001A, (s32)callPacket, 0x40, (s32)send, state->destination, sendBytes) == 0) {
            sif_rpc_free_packet((s32)callPacket);
            return -2;
        }
        return 0;
    }
    config.init_count = 0;
    config.option = str_sce_mrpc_call;
    config.max_count = 1;
    replySemaphore = create_sema(&config);
    state->replySemaphore = replySemaphore;
    if (replySemaphore < 0) {
        sif_rpc_free_packet((s32)callPacket);
        return -3;
    }
    callPacket->requestReply = 1;
    if (sceSifSendCmd(0x8000001A, (s32)callPacket, 0x40, (s32)send, state->destination, sendBytes) == 0) {
        sif_rpc_free_packet((s32)callPacket);
        delete_sema(replySemaphore);
        return -2;
    }
    wait_sema(replySemaphore);
    delete_sema(replySemaphore);
    return 0;
}
