/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 text_area_tag_vtable[];
extern u8 ui_widget_base_vtable[];
extern void text_area_tag_free_buffers(void *);
extern void ui_widget_delete(void *);

/* Destroys a text area tag: frees its buffers, restores the base vtable and frees the object
   when bit 0 of the flag is set. */
void text_area_tag_destroy(u8 *tag, s32 flags)
{
    *(u32 *)(tag + 0xB0) = (u32)text_area_tag_vtable;
    text_area_tag_free_buffers(tag);
    *(u32 *)(tag + 0xB0) = (u32)ui_widget_base_vtable;
    if (flags & 1) {
        ui_widget_delete(tag);
    }
}
