/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

extern s32 isceSifSendCmd(s32, void *, s32, s32, s32, s32);

/* Alarm callback that retries sending a bind reply packet; returns 0x800 while the send fails
   and 0 once it succeeds. */
s32 sif_rpc_retry_bind_reply(s32 a, s32 b, s32 c, void *packet) {
    return isceSifSendCmd(0x80000008, packet, 0x40, 0, 0, 0) ? 0 : 0x800;
}
