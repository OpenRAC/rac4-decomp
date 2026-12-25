/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern u8 D_0019E8D8[];
extern void web_copy_string(void *, void *, s32);

/* Copies a default string into the 0x40-byte field at 0x38 of a widget. */
void func_01F0C19C(u8 *widget) {
    web_copy_string(widget + 0x38, D_0019E8D8, 0x40);
}
