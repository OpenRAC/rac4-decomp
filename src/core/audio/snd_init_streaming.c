#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 snd_dispatch_callbacks(void);
extern s32 snd_send_sync_command(s32 id, s32 size, void *data);
extern s32 snd_cd_sync(s32 arg0);

s32 snd_streaming_ready = 0;
s32 snd_bank_load_pending = 0;

/* Starts sound streaming (command 0x2A with four words), waiting first for any pending work.
   Returns the result, which is also stored; returns 0 if already started. From rac3-decomp's func_0013CA30. */
s32 snd_init_streaming(s32 a, s32 b, s32 c, s32 d) {
    s32 payload[4];
    if (snd_streaming_ready == 1) return 0;
    if (snd_bank_load_pending != 0) {
        while (snd_dispatch_callbacks() != 0) {
        }
    }
    snd_cd_sync(0);
    payload[0] = a;
    payload[1] = b;
    payload[2] = c;
    payload[3] = d;
    return snd_streaming_ready = snd_send_sync_command(0x2A, 0x10, payload);
}
