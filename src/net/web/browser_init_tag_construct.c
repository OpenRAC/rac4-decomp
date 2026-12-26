/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 browser_init_tag_vtable[];
extern void ui_widget_init(void *);
extern s32 browser_init_tag_set_default_name(void *);

/* Constructs a 0xB4-byte widget: common widget setup, its class table and the default string. */
s32 browser_init_tag_construct(u8 *widget)
{
    ui_widget_init(widget);
    *(u32 *)(widget + 0xB0) = (u32)browser_init_tag_vtable;
    return browser_init_tag_set_default_name(widget);
}
