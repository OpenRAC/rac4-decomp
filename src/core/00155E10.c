/* cflags: @ee29 -O2 -G0 */
#include "common.h"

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
extern char D_001A4638[];
extern char D_001A4660[];
extern char D_001A4670[];
extern u8 D_001BB840[];
extern void func_001294F0(const char *, ...);
extern s32 func_00126BA0(void *);
extern s32 func_00126BE0(s32);
extern s32 func_00126BB0(s32);
extern RingPacketSlot *func_00155C20(RingPacketPool *);
extern void func_00155CC8(RingPacketHeader *);
extern s32 func_00129B18(s32, s32, s32, s32, s32, s32);

/* ring_rpc_bind: Bind client to service with capacity and two service options. Only mode zero is
 * supported. Return 0 after the reply or a negative setup error. The caller checks the server
 * field. */
s32 func_00155E10(RingBindClient *client, s32 service, s32 mode, s32 capacity, s32 optionA, s32 optionB) {
    RingLockConfig config;
    RingBindPacket *bindPacket;
    s32 replySemaphore;

    if (mode != 0) {
        func_001294F0(D_001A4638);
        return -1;
    }
    config.init_count = 1;
    config.option = D_001A4660;
    config.max_count = 1;
    client->lock = func_00126BA0(&config);
    if (client->lock < 0) {
        return -3;
    }
    func_00126BE0(client->lock);
    client->service = service;
    client->server = 0;
    client->capacity = capacity;
    client->optionA = optionA;
    client->optionB = optionB;
    bindPacket = func_00155C20(D_001BB840);
    if (bindPacket == 0) {
        func_00126BB0(client->lock);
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
    config.option = D_001A4670;
    config.init_count = 0;
    client->replySemaphore = func_00126BA0(&config);
    replySemaphore = client->replySemaphore;
    if (replySemaphore < 0) {
        func_00155CC8((s32)bindPacket);
        func_00126BB0(client->lock);
        return -3;
    }
    if (func_00129B18(0x80000019, (s32)bindPacket, 0x40, 0, 0, 0) == 0) {
        func_00155CC8((s32)bindPacket);
        func_00126BB0(replySemaphore);
        func_00126BB0(client->lock);
        return -2;
    }
    func_00126BE0(replySemaphore);
    func_00126BB0(replySemaphore);
    /* A missing server leaves the caller free to retry with a new lock. */
    if (client->server == 0) {
        func_00126BB0(client->lock);
    }
    return 0;
}
