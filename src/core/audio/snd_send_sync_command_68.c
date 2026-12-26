#include "common.h"
#include "names/core.h"

extern s32 snd_send_sync_command(s32, s32, s32 *);

/* Sends sound command 0x68 synchronously with four words; the size passed is the third argument
   plus 12. */
s32 snd_send_sync_command_68(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 payload[4];
    payload[0] = arg0;
    payload[1] = arg1;
    payload[2] = arg2;
    payload[3] = arg3;
    return snd_send_sync_command(0x68, arg2 + 0xC, payload);
}
