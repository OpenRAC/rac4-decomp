#include "common.h"
#include "names/core.h"

extern s32 isceSifSendCmd(s32, void *, s32, s32, s32, s32);

/* Alarm callback that retries sending a data-reply end packet; returns 0x800 (the delay before
   the next try) while the send fails and 0 once it succeeds. */
s32 sif_rpc_retry_data_reply(s32 arg0, s32 arg1, s32 arg2, void *packet) {
	s32 retry_delay;
	if (isceSifSendCmd(0x80000008, packet, 0x40, *(s32 *)((char *)packet + 0x24), *(s32 *)((char *)packet + 0x28), *(s32 *)((char *)packet + 0x2C)) != 0) {
		retry_delay = 0;
	} else {
		retry_delay = 0x800;
	}
	return retry_delay;
}
