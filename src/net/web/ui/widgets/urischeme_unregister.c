/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"

s32 urischeme_mgr_get_instance();
s32 urischeme_mgr_remove_handler();

/* Passes arg0 and the single object from `urischeme_mgr_get_instance` to `urischeme_mgr_remove_handler`. */
s32 urischeme_unregister(s32 arg0) {
    s32 result = urischeme_mgr_get_instance();
    return urischeme_mgr_remove_handler(result, arg0);
}
