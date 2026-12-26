/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 text_tag_vtable[];
extern u8 ui_widget_base_vtable[];
extern void text_tag_cleanup(void *);
extern void ui_widget_delete(void *);

/* Destructor of a widget class: restores its table, runs its cleanup, then the base one, and
   frees it when bit 0 of the flags is set. */
void text_tag_destroy(u8 *widget, s32 flags)
{
    *(u32 *)(widget + 0xB0) = (u32)text_tag_vtable;
    text_tag_cleanup(widget);
    *(u32 *)(widget + 0xB0) = (u32)ui_widget_base_vtable;
    if (flags & 1) {
        ui_widget_delete(widget);
    }
}
