/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013D120 (NTSC-U func_0013D120, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 snd_send_sync_command(s32, s32, void *);
/* Sends sound command 0x3E with five words and waits for it. */
s32 snd_send_sync_command_3e(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 payload[5];
    payload[0] = a;
    payload[1] = b;
    payload[2] = c;
    payload[3] = d;
    payload[4] = e;
    return snd_send_sync_command(0x3E, 0x14, payload);
}
