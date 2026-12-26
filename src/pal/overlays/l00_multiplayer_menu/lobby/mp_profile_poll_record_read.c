#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern void net_run_wait_update_callback_pal(void);
extern void sce_gs_sync_v(s32 a);
extern void memcard_update(void);
extern s32 memcard_get_patch_write_size(s32 a);
s32 level_patch_table = 0;

s32 mp_profile_poll_record_read(void) {
    s32 zero = 0;
    net_run_wait_update_callback_pal();
    sce_gs_sync_v(0);
    memcard_update();
    return ~memcard_get_patch_write_size(level_patch_table) < zero;
}
