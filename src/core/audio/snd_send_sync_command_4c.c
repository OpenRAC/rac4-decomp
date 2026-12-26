#include "common.h"
#include "names/core.h"

extern s32 snd_send_sync_command(s32 code, s32 len, s32 *args);

/* Sends sound command 0x4C with seven words and waits for it. */
s32 snd_send_sync_command_4c(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 payload[7];

    payload[0] = a0;
    payload[1] = a1;
    payload[2] = a2;
    payload[3] = a3;
    payload[4] = a4;
    payload[5] = a5;
    payload[6] = a6;

    return snd_send_sync_command(0x4C, 0x1C, payload);
}
