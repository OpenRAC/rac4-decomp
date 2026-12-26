/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct BrowserInitTag BrowserInitTag;
struct BrowserInitTag {
    char _p0[0xB0];
    void *vtable;
};

void ui_widget_delete(void *);
extern s32 ui_widget_base_vtable[];

/* Destroys a 0xB4-byte widget and frees it when bit 0 of `flags` is set. */
void browser_init_tag_destruct(BrowserInitTag *widget, s32 flags) {
    s32 should_free;

    should_free = flags & 1;
    widget->vtable = ui_widget_base_vtable;
    if (should_free != 0) {
        ui_widget_delete(widget);
    }
}
