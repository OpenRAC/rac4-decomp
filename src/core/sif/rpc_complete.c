/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

typedef struct { u8 pad[0x10]; u32 flags; s32 self; s32 serial; } RpcPacketHeader;
typedef struct {
    RpcPacketHeader *packet;
    s32 serial;
    s32 semaphore;
    u8 padC[8];
    s32 buffer;
    s32 globalPointer;
    s32 (*callback)(s32);
    s32 argument;
    s32 server;
} RpcClient;
typedef struct {
    u8 pad[0x1C];
    RpcClient *client;
    u32 command;
    s32 server;
    s32 buffer;
} RpcCompletionPacket;
extern void interrupt_signal_sema(s32);

/* rpc_complete: Finish the request described by reply. Install the server binding or run the
 * call callback with its saved global pointer, wake any waiter and release the packet. */
void rpc_complete(RpcCompletionPacket *reply) {
    RpcClient *client;
    switch (reply->command) {
    case 0x8000000B:
    case 0x8000000C:
        break;
    case 0x8000000A:
        client = reply->client;
        if (client->callback != 0) {
            void *previousGp = CpuSwapGp((void *)client->globalPointer);
            client->callback(client->argument);
            CpuSwapGp(previousGp);
        }
        break;
    case 0x80000009:
        reply->client->server = reply->server;
        reply->client->buffer = reply->buffer;
        break;
    }
    client = reply->client;
    if (client->semaphore >= 0) {
        interrupt_signal_sema(client->semaphore);
    }
    sif_rpc_free_packet_core(client->packet);
    client->packet = 0;
}
