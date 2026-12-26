#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void flush_cache(s32);
extern s32 sce_cd_sync_s(void);
extern void snd_dispatch_callbacks(void);
extern s32 snd_cd_read_done;
extern volatile u32 snd_cd_status_short_view[];

s32 snd_streaming_ready = 0;

/* Waits until `snd_cd_status_short_view`[0] becomes zero; returns 1 when arg0 is 1 and the flag was not already set. */
s32 snd_cd_sync(s32 arg0) {
    s32 f;

    if (snd_streaming_ready == 0) {
        return sce_cd_sync_s();
    }
    flush_cache(0);
    f = snd_cd_status_short_view[0] == 0;
    snd_cd_read_done = f;
    if (f == 1) {
        return 0;
    }
    if (arg0 == 1) {
        return 1;
    }
    if (f == 0) {
        do {
            snd_dispatch_callbacks();
            flush_cache(0);
            f = snd_cd_status_short_view[0] == 0;
            snd_cd_read_done = f;
        } while (f == 0);
    }
    return 0;
}
