/* cflags: -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"
extern u8 D_0017123D;
extern s32 level_asset_load_start(u32, s32);
extern s32 level_asset_load_request(u32);
extern s32 level_asset_load_request_and_start(s32);

/* When the byte at D_0017123D is set, either calls a routine with 1 (second argument nonzero) or
   the two-step routine; otherwise calls the load request routine. */
s32 mission_world_request_load(s32 index, s32 mode)
{
    if (D_0017123D != 0) {
        if (mode != 0)
            return level_asset_load_start((u32)index, 1);
        return level_asset_load_request_and_start(index);
    }
    return level_asset_load_request((u32)index);
}
