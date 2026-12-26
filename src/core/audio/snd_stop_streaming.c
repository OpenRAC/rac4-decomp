#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 snd_dispatch_callbacks(void);
extern void snd_send_sync_command(s32 id, s32 size, void *data);
extern s32 snd_cd_sync(s32 arg0);

/* Flags checked by `snd_stop_streaming`, defined in this file because they are reached through $gp. */
s32 snd_streaming_ready = 0;
s32 snd_bank_load_pending = 0;

/* Waits for a flag to clear, then calls two routines and clears the first flag. */
void snd_stop_streaming(void) {
    if (snd_streaming_ready != 0) {
        if (snd_bank_load_pending != 0) {
            do {
            } while (snd_dispatch_callbacks() != 0);
        }
        snd_cd_sync(0);
        snd_send_sync_command(0x35, 0, 0);
        snd_streaming_ready = 0;
    }
}
