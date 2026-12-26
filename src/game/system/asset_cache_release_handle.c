#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release(void *arg0);
extern u8 asset_cache_entries_short[];

/* Scan the 0x280-byte table at `asset_cache_entries_short` in 0x14-byte steps for an entry whose word at offset 4 equals arg0, then call `asset_cache_release` on it. */
void asset_cache_release_handle(s32 arg0) {
    s32 *p = (s32 *)asset_cache_entries_short;
    s32 *end = (s32 *)(asset_cache_entries_short + 0x280);

    while (1) {
        if (p[1] == arg0) {
            asset_cache_release(p);
            return;
        }
        p += 5;
        if ((s32)p >= (s32)end) {
            return;
        }
    }
}
