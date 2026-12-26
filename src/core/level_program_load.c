#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 current_level;
extern s32 level_core_data_short;
extern char net_config_init[];
s32 overlay_load_sections(void *, void *);
void level_patches_apply(s32);
/* Calls `overlay_load_sections` on the block at `level_core_data_short`, then `level_patches_apply` on `current_level`, and returns the first result. */
s32 level_program_load(void) {
    s32 temp_s0;
    s32 p;

    p = level_core_data_short;
    temp_s0 = overlay_load_sections((void *)(*(s32 *)(p + 8) + p), net_config_init);
    level_patches_apply(current_level);
    return temp_s0;
}
