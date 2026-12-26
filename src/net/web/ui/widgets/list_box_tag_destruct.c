/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 list_box_tag_vtable[];
extern u8 ui_widget_base_vtable[];
extern void ui_list_free_items(void *);
extern void ui_widget_delete(void *);

/* Destructor: resets the virtual table and frees the object when bit 0 of flag is set. */
void list_box_tag_destruct(u8 *self, s32 flag)
{
    *(u32 *)(self + 0xB0) = (u32)list_box_tag_vtable;
    ui_list_free_items(self);
    *(u32 *)(self + 0xB0) = (u32)ui_widget_base_vtable;
    if (flag & 1) {
        ui_widget_delete(self);
    }
}
