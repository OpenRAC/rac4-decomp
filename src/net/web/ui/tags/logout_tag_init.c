/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 logout_tag_vtable[];
extern void ui_widget_init(void *);
extern s32 logout_tag_set_defaults(void *);

/* Stores the virtual table `logout_tag_vtable` in the object at +0xB0. */
s32 logout_tag_init(u8 *obj)
{
    ui_widget_init(obj);
    *(u32 *)(obj + 0xB0) = (u32)logout_tag_vtable;
    return logout_tag_set_defaults(obj);
}
