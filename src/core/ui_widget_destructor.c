/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 ui_widget_base_vtable[];
extern void ui_widget_delete(void *);
/* Install the table and conditionally dispatch. */
void ui_widget_destructor(char *p, s32 flags)
{
    *(u8 **)(p + 0xb0) = ui_widget_base_vtable;
    if (flags & 1) ui_widget_delete(p);
}
