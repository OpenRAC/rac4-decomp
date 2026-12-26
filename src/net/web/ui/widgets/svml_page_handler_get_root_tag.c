/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 str_svml_6[];
#define D_0019E448 (D_0019E448_[0])

/* Returns the address of `str_svml_6_full`. */
void *svml_page_handler_get_root_tag(void) {
    return &str_svml_6_full;
}
