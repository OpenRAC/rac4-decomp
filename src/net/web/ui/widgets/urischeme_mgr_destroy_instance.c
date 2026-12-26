/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 urischeme_mgr_destruct(void *, s32);
extern s32 urischeme_mgr_instance_short_view[];
#define D_1B7FA0 (D_1B7FA0_[0])

/* Resets the single object at `urischeme_mgr_instance`. */
void urischeme_mgr_destroy_instance(void) {
    urischeme_mgr_destruct(&urischeme_mgr_instance_short, 2);
}
