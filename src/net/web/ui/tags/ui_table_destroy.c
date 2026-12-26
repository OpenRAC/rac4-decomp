/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 ui_table_vtable[];
extern u8 ui_widget_base_vtable[];
extern void ui_table_free_data(void *);
extern void ui_widget_delete(void *);

/* Destructor: sets the virtual table, releases the table buffers and frees the object when bit 0
   of flag is set. */
void ui_table_destroy(u8 *self, s32 flag)
{
    *(u32 *)(self + 0xB0) = (u32)ui_table_vtable;
    ui_table_free_data(self);
    *(u32 *)(self + 0xB0) = (u32)ui_widget_base_vtable;
    if (flag & 1) {
        ui_widget_delete(self);
    }
}
