/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 checkbox_input_tag_vtable[];
extern u8 ui_widget_base_vtable[];
extern void checkbox_input_tag_free_data(void *);
extern void ui_widget_delete(void *);

/* Destroys a checkbox tag and frees it when bit 0 of the flag is set. */
void checkbox_input_tag_destroy(u8 *tag, s32 flags)
{
    *(u32 *)(tag + 0xB0) = (u32)checkbox_input_tag_vtable;
    checkbox_input_tag_free_data(tag);
    *(u32 *)(tag + 0xB0) = (u32)ui_widget_base_vtable;
    if (flags & 1) {
        ui_widget_delete(tag);
    }
}
