#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 staging_buffer_pool_short[];
extern s32 staging_buffer_pool_level[];

// Copy the first word of `staging_buffer_pool_short` into its 0x30 slot and clear the 0x34 slot,
// then clear the first two words of 64 entries of `staging_buffer_pool_level` (stride 0x10).
void staging_buffer_pool_reset_level(void) {
    s32 value = staging_buffer_pool_short[0];
    u8 *p = (u8 *)staging_buffer_pool_level;
    s32 i;

    *(s32 *)((u8 *)staging_buffer_pool_short + 0x34) = 0;
    *(s32 *)((u8 *)staging_buffer_pool_short + 0x30) = value;
    for (i = 0x3F; i >= 0; i--) {
        *(s32 *)(p + 0x0) = 0;
        *(s32 *)(p + 0x4) = 0;
        p += 0x10;
    }
}
