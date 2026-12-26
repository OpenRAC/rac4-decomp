/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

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
    u8 pad0[0x14];
    s32 self;
    volatile s32 requestId; /* volatile: the reply handler, from the SIF interrupt */
    s32 client;
    s32 service;
    s32 server;
} RingClosePacket;
typedef struct {
    void *packet;
    s32 id;
    volatile s32 replySemaphore; /* volatile: the reply handler, from the SIF interrupt */
    u8 padC[4];
    s32 service;
    u8 pad14[0x10];
    s32 server;
    s32 lock;
    volatile s32 result; /* volatile: the reply handler, from the SIF interrupt */
} RingCloseClient;
typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    u32 option;
} RingReplyConfig;
extern char str_sce_mrpc_unbind[];

/* ring_rpc_unbind: Send the service and server of client in command 0x1D with a fresh reply
 * semaphore. Require mode zero. Return the reply or a negative error. A result of 1 deletes the
 * client lock. */
s32 ring_rpc_unbind(RingCloseClient *client, s32 mode) {
    RingReplyConfig config;
    RingClosePacket *closePacket;
    s32 replySemaphore;
    volatile s32 *lock = &client->lock; /* volatile: other threads and the reply handler use the lock */

    if (mode != 0) {
        kprintf(str_mode_must_be_0_in_this);
        return -1;
    }
    wait_sema(*lock);
    closePacket = (RingClosePacket *)get_available_rpc_packet(ring_rpc_packet_pool);
    if (closePacket == 0) {
        return -1;
    }
    client->packet = closePacket;
    client->id = closePacket->requestId;
    closePacket->self = (s32)closePacket;
    closePacket->service = client->service;
    closePacket->client = (s32)client;
    closePacket->server = client->server;
    config.option = (u32)str_sce_mrpc_unbind;
    config.init_count = 0;
    config.max_count = 1;
    client->replySemaphore = create_sema(&config);
    replySemaphore = client->replySemaphore;
    if (replySemaphore < 0) {
        sif_rpc_free_packet((s32)closePacket);
        return -3;
    }
    if (sceSifSendCmd(0x8000001D, (s32)closePacket, 0x40, 0, 0, 0) == 0) {
        sif_rpc_free_packet((s32)closePacket);
        delete_sema(replySemaphore);
        return -2;
    }
    wait_sema(replySemaphore);
    delete_sema(replySemaphore);
    if (client->result == 1) {
        delete_sema(client->lock);
    }
    return client->result;
}
