/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_browser_init_tag[];
extern s32 web_copy_string(void *, void *, s32);

/* Copies a default string into the 0x40-byte field at 0x38 of a widget. */
s32 browser_init_tag_set_default_name(u8 *widget) {
    return web_copy_string(widget + 0x38, str_browser_init_tag, 0x40);
}
