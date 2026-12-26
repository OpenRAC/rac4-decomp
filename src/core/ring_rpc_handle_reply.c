/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct { u8 pad[0x10]; u32 flags; s32 self; s32 requestId; } RingPacketHeader;
typedef struct {
    s32 packet;
    u8 pad4[4];
    s32 replySemaphore;
    u8 padC[8];
    s32 destination;
    void *gp;
    void (*callback)(void *);
    void *context;
    s32 server;
    s32 lock;
    s32 closeResult;
} RingReplyClient;
typedef struct {
    u8 pad0[0x1C];
    RingReplyClient *client;
    u32 command;
    s32 value;
    s32 destination;
} RingReply;
extern void interrupt_signal_sema(s32);
extern void sif_rpc_free_packet(RingPacketHeader *);

/* ring_rpc_handle_reply: Route reply by command. Complete the call or update the binding, wake
 * waiters and release the client's packet. */
void ring_rpc_handle_reply(RingReply *reply) {
    RingReplyClient *client;
    RingReplyClient *owner;

    switch (reply->command) {
    /* Run the callback with the caller's global pointer. */
    case 0x8000001A:
        client = reply->client;
        if (client->callback != 0) {
            void *savedGp = CpuSwapGp(client->gp);
            client->callback(client->context);
            CpuSwapGp(savedGp);
        }
        interrupt_signal_sema(client->lock);
        break;
    /* The bind reply supplies the server and DMA destination. */
    case 0x80000019:
        client = reply->client;
        client->server = reply->value;
        client->destination = reply->destination;
        interrupt_signal_sema(client->lock);
        break;
    case 0x8000001C:
        break;
    case 0x8000001D:
        client = reply->client;
        client->closeResult = reply->value;
        interrupt_signal_sema(client->lock);
        break;
    }
    owner = reply->client;
    if (owner->replySemaphore >= 0) {
        interrupt_signal_sema(owner->replySemaphore);
    }
    sif_rpc_free_packet(owner->packet);
    owner->packet = 0;
}
