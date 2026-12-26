/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

void libc_atexit(void *);
void urischeme_mgr_construct(void *);
extern s32 urischeme_mgr_initialized[];
extern s32 urischeme_mgr_instance[];
void urischeme_mgr_destroy_instance();

/* Returns the single object at `urischeme_mgr_instance`; on first use constructs it and registers
   `urischeme_mgr_destroy_instance` to run at exit, probably through atexit. */
void *urischeme_mgr_get_instance(void) {
    if (urischeme_mgr_initialized[0] == 0) {
        urischeme_mgr_construct(urischeme_mgr_instance);
        urischeme_mgr_initialized[0] = 1;
        libc_atexit(urischeme_mgr_destroy_instance);
    }
    return urischeme_mgr_instance;
}
