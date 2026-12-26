#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void net_run_wait_update_callback(void);
extern s32 sce_gs_sync_v(s32);
extern void func_L00_005D7530();
extern s32 memcard_get_patch_write_size(s32);
s32 level_patch_table = 0;

/* Runs setup calls and returns whether `memcard_get_patch_write_size`(`level_patch_table`) is non-negative. */
s32 mp_profile_poll_record_read(void) {
    s32 zero;

    net_run_wait_update_callback();
    zero = 0;
    sce_gs_sync_v(zero);
    func_L00_005D7530();
    return ~memcard_get_patch_write_size(level_patch_table) < zero;
}
