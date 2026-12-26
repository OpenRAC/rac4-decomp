/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    void *text;
} ListBoxItem;

typedef struct {
    u8 pad0[8];
    s32 heap;
} UiWidgetContext;

typedef struct {
    u8 pad0[0x80];
    UiWidgetContext *context;
    u8 pad84[0x3C];
    ListBoxItem *items[100];
    s32 max_items;
    u8 pad254[4];
    s32 item_count;
} ListBoxTag;

extern char str_list_box_tag_cpp[];
extern void assert_fail(const char *, s32);
extern ListBoxItem *heap_alloc(s32, s32, s32, s32, const char *);

/* Adds an item to a list, in a new entry of its own; 0 when the list is full. */
s32 list_box_tag_add_item(ListBoxTag *list, void *item) {
    ListBoxItem *entry;
    register s32 count __asm__("$3"); /* FAKEMATCH: a pin; local-alloc serves the slot address first and gives it $v1, the disc gives that to count. */

    if (item == NULL) {
        assert_fail(str_list_box_tag_cpp, 0x253);
    }
    if (list->max_items > 100) {
        assert_fail(str_list_box_tag_cpp, 0x254);
    }
    if (list->item_count < list->max_items) {
        entry = heap_alloc(list->context->heap, 0x1C, 0, 0x258, str_list_box_tag_cpp);
        count = list->item_count;
        entry->text = item;
        list->item_count = count + 1;
        list->items[count] = entry;
        return 1;
    }
    return 0;
}
