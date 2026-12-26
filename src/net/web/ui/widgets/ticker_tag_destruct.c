/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 ticker_tag_vtable[];
extern u8 ui_widget_base_vtable[];
extern void func_01F0BDCC(void *);
extern void ui_widget_delete(void *);

/* Destroys a 0xC8-byte widget and frees it when bit 0 of `flags` is set. */
void ticker_tag_destruct(u8 *widget, s32 flags)
{
    *(u32 *)(widget + 0xB0) = (u32)ticker_tag_vtable;
    func_01F0BDCC(widget);
    *(u32 *)(widget + 0xB0) = (u32)ui_widget_base_vtable;
    if (flags & 1) {
        ui_widget_delete(widget);
    }
}
