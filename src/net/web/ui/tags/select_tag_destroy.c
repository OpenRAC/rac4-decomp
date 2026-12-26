/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SelectTag SelectTag;
struct SelectTag {
    char _p0[0xB0];
    void *vtable;
    char _pB4[0x18];
    s32 item_elements;
    s32 item_values;
};

s32 web_get_heap();
s32 heap_free(s32, s32);
s32 ui_widget_delete(void *);
extern s32 ui_widget_base_vtable[];
extern s32 select_tag_vtable[];

/* Destructor of the list widget: frees its two item arrays, runs the base cleanup and frees it
   when bit 0 of the flags is set. */
void select_tag_destroy(SelectTag *widget, s32 flags) {
    widget->vtable = select_tag_vtable;
    if (widget->item_elements != 0) {
        heap_free(web_get_heap(), widget->item_elements);
        widget->item_elements = 0;
    }
    if (widget->item_values != 0) {
        heap_free(web_get_heap(), widget->item_values);
        widget->item_values = 0;
    }
    widget->vtable = ui_widget_base_vtable;
    if (flags & 1) {
        ui_widget_delete(widget);
    }
}
