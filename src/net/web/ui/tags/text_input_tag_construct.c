/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void ui_widget_init();
extern void text_input_tag_parse(void *, s32, s32, s32);
extern s32 text_input_tag_vtable[];

/* Constructs a text input tag and, unless the last argument is set, reads its settings from the
   node. */
void text_input_tag_construct(void *tag, s32 node, s32 forms, s32 arg3, s32 skip_parse) {
    ui_widget_init(tag, node, arg3);
    *(s32 **)((u8 *)tag + 0xB0) = text_input_tag_vtable;
    if (skip_parse == 0) {
        text_input_tag_parse(tag, node, forms, arg3);
    }
}
