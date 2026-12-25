/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 sif_send_cmd_common(u32 command, u32 mode, void *packet, s32 packetSize,
                         const void *extra, u32 remoteAddress, s32 extraSize);

/* Sends a SIF command from interrupt context. */
s32 isceSifSendCmd(u32 command, void *packet, s32 packet_size, const void *extra, u32 remote_address, s32 extra_size)
{
    return sif_send_cmd_common(command, 1, packet, packet_size,
                         extra, remote_address, extra_size);
}
