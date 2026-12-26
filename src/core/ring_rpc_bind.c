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
typedef struct {
    s32 count;
    s32 max_count;
    s32 init_count;
    s32 wait_threads;
    u32 attr;
    void *option;
} RingLockConfig;
typedef struct {
    u8 pad0[0x14];
    void *self;
    s32 requestId;
    void *client;
    s32 service;
    s32 capacity;
    s32 optionA;
    s32 optionB;
} RingBindPacket;
typedef struct {
    RingBindPacket *volatile packet; /* volatile: the reply handler, from the SIF interrupt */
    volatile s32 id; /* volatile: the reply handler, from the SIF interrupt */
    volatile s32 replySemaphore; /* volatile: the reply handler, from the SIF interrupt */
    u8 padC[4];
    s32 service;
    u8 pad14[0x10];
    volatile s32 server; /* volatile: the reply handler, from the SIF interrupt */
    volatile s32 lock; /* volatile: the reply handler, from the SIF interrupt */
    u8 pad2C[4];
    s32 capacity;
    s32 optionA;
    s32 optionB;
} RingBindClient;
extern char str_mode_must_be_0_in_this[];
extern char str_sce_mrpc_bind0[];
extern char str_sce_mrpc_bind1[];
extern u8 ring_rpc_packet_pool[];
extern void kprintf(const char *, ...);
extern s32 create_sema(void *);
extern s32 wait_sema(s32);
extern s32 delete_sema(s32);
extern RingPacketSlot *get_available_rpc_packet(RingPacketPool *);
extern void sif_rpc_free_packet(RingPacketHeader *);
extern s32 sceSifSendCmd(s32, s32, s32, s32, s32, s32);

/* ring_rpc_bind: Bind client to service with capacity and two service options. Only mode zero is
 * supported. Return 0 after the reply or a negative setup error. The caller checks the server
 * field. */
s32 ring_rpc_bind(RingBindClient *client, s32 service, s32 mode, s32 capacity, s32 optionA, s32 optionB) {
    RingLockConfig config;
    RingBindPacket *bindPacket;
    s32 replySemaphore;

    if (mode != 0) {
        kprintf(str_mode_must_be_0_in_this);
        return -1;
    }
    config.init_count = 1;
    config.option = str_sce_mrpc_bind0;
    config.max_count = 1;
    client->lock = create_sema(&config);
    if (client->lock < 0) {
        return -3;
    }
    wait_sema(client->lock);
    client->service = service;
    client->server = 0;
    client->capacity = capacity;
    client->optionA = optionA;
    client->optionB = optionB;
    bindPacket = get_available_rpc_packet(ring_rpc_packet_pool);
    if (bindPacket == 0) {
        delete_sema(client->lock);
        return -1;
    }
    client->packet = bindPacket;
    client->id = bindPacket->requestId;
    bindPacket->service = service;
    bindPacket->capacity = capacity;
    bindPacket->optionA = optionA;
    bindPacket->optionB = optionB;
    bindPacket->self = bindPacket;
    bindPacket->client = (void *)client;
    config.max_count = 1;
    config.option = str_sce_mrpc_bind1;
    config.init_count = 0;
    client->replySemaphore = create_sema(&config);
    replySemaphore = client->replySemaphore;
    if (replySemaphore < 0) {
        sif_rpc_free_packet((s32)bindPacket);
        delete_sema(client->lock);
        return -3;
    }
    if (sceSifSendCmd(0x80000019, (s32)bindPacket, 0x40, 0, 0, 0) == 0) {
        sif_rpc_free_packet((s32)bindPacket);
        delete_sema(replySemaphore);
        delete_sema(client->lock);
        return -2;
    }
    wait_sema(replySemaphore);
    delete_sema(replySemaphore);
    /* A missing server leaves the caller free to retry with a new lock. */
    if (client->server == 0) {
        delete_sema(client->lock);
    }
    return 0;
}
