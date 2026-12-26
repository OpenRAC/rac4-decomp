#include "common.h"
#include "names/core.h"
/* Ported from rac3-decomp's func_0013D080 (src/boot_elf/core/13C8D0.c, GPL-3.0), the same code in both games. */

extern s32 snd_send_sync_command(s32, s32, void *);
/* Sends sound command 0x3B with six words and waits for it. */
s32 snd_send_sync_command_3b(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f) {
    s32 payload[6];
    payload[0] = a;
    payload[1] = b;
    payload[2] = c;
    payload[3] = d;
    payload[4] = e;
    payload[5] = f;
    return snd_send_sync_command(0x3B, 0x18, payload);
}
