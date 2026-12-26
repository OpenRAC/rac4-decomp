/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBox ListBox;
typedef struct UiWidgetContext UiWidgetContext;
struct UiWidgetContext {
    char _p0[0x8];
    s32 heap;
};
struct ListBox {
    char _p0[0x80];
    UiWidgetContext *context;
    char _p84[0x2C];
    void *vtable;
    char _pB4[0xC];
    s32 items;
    char _pC4[0x14];
    s32 timer;
    char _pDC[0x4];
    s32 row_ids;
};

s32 heap_free(s32, s32);
void timer_delete(s32, s32);
s32 ui_widget_delete(void *);
extern s32 ui_widget_base_vtable[];
extern s32 ui_list_box_vtable[];

/* Destroys a list box: releases its timer and item arrays, and frees the list box when bit 0 of
   `flags` is set. */
void ui_list_box_destruct(ListBox *list, s32 flags) {
    s32 item_ids;
    s32 timer;
    s32 items;

    list->vtable = ui_list_box_vtable;
    timer = list->timer;
    if (timer != 0) {
        timer_delete(timer, 3);
    }
    items = list->items;
    if (items != 0) {
        heap_free(list->context->heap, items);
    }
    item_ids = list->row_ids;
    if (item_ids != 0) {
        heap_free(list->context->heap, item_ids);
    }
    list->vtable = ui_widget_base_vtable;
    if (flags & 1) {
        ui_widget_delete(list);
    }
}
