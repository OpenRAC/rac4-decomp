#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
extern s32 is_online_game;
extern s32 snd_queue_sound_memory_transfer(const void *, u32, u32, void (*)(s32, s32 *), s32 *);
extern void sound_store_result_callback(s32, s32 *);
extern void flush_cache(s32), voice_headset_update(void);
extern s32 sce_gs_sync_v(s32), net_update(void);
extern s32 snd_dispatch_callbacks(void);
/* Starts a transfer of size bytes to the destination and waits for its callback to store a
   result, running the frame services meanwhile. The destination is probably sound memory. */
void snd_bank_load_wait(const void *source, s32 *handle, u32 address, u32 size)
{
    *handle = -1;
    snd_queue_sound_memory_transfer(source, address, size, sound_store_result_callback, handle);
    do {
        flush_cache(0);
        sce_gs_sync_v(0);
        snd_dispatch_callbacks();
        if (is_online_game == 1) {
            voice_headset_update();
            net_update();
        }
    } while (*handle == -1);
}
