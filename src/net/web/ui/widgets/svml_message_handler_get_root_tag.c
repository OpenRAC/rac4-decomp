/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 str_svml_7[];
#define D_0019E450 (D_0019E450_[0])

/* Returns the address of `str_svml_7_full`. */
void *svml_message_handler_get_root_tag(void) {
    return &str_svml_7_full;
}
