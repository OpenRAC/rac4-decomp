/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct Client Client;
typedef struct Packet {
    u32 words[16];
} Packet;

extern Packet *sif_rpc_get_fpacket(Client *client);
extern Packet *sif_rpc_get_fpacket_by_index(Client *client, s32 index);
extern s32 isceSifSendCmd(u32 command, void *packet, s32 size,
                         const void *extra, u32 remoteAddress, s32 extraSize);
extern s32 sif_rpc_retry_data_reply(u32 unusedHandle, u64 unusedPeriod, u64 unusedElapsed,
                         Packet *packet);
extern s32 i_set_alarm(u64 delay, s32 (*callback)(u32, u64, u64, Packet *),
                         Packet *packet);

/* Handles a request for remote data: copies the requested block back to the caller with the end
   command, setting an alarm to retry if the send fails. */
void sif_rpc_rdata_handler(Packet *request, Client *pool)
{
    Packet *packet;

    if (request->words[4] & 4) {
        packet = sif_rpc_get_fpacket_by_index(pool, request->words[4] >> 16);
    } else {
        packet = sif_rpc_get_fpacket(pool);
    }
    {
        u32 selfAddress = request->words[5];
        u32 clientAddress = request->words[7];

        packet->words[5] = selfAddress;
        packet->words[7] = clientAddress;
    }
    packet->words[8] = 0x8000000C;
    packet->words[9] = request->words[8];
    packet->words[10] = request->words[9];
    packet->words[11] = request->words[10];
    if (isceSifSendCmd(0x80000008, packet, 64,
                      (const void *)request->words[8], request->words[9],
                      (s32)request->words[10]) == 0) {
        i_set_alarm(2048, sif_rpc_retry_data_reply, packet);
    }
}
