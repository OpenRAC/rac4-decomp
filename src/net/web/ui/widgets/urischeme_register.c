/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 urischeme_mgr_get_instance();
s32 urischeme_mgr_add_names(s32, s32, s32);

/* Passes its two arguments to `urischeme_mgr_add_names` on the single object from `urischeme_mgr_get_instance`. */
s32 urischeme_register(s32 arg0, s32 arg1) {
    return urischeme_mgr_add_names(urischeme_mgr_get_instance(), arg0, arg1);
}
