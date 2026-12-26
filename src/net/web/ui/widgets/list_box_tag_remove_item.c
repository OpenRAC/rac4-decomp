/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBoxTag {
    u8 pad0[0xC0];
    void *items[100];
    s32 max_items;
    s32 max_visible_items;
    s32 item_count;
} ListBoxTag;

extern void assert_fail(char *arg0, s32 arg1);
extern char str_list_box_tag_cpp[];


/* Removes the item at the index by shifting the later ones down. Returns 0 when there is no such
   item. */
s32 list_box_tag_remove_item(ListBoxTag *list, s32 index) {
    s32 i;
    s32 valid;
    s32 n;
    s32 m;
    void **p;

    if (list->max_items >= 0x65) {
        assert_fail(str_list_box_tag_cpp, 0x273);
    }
    n = list->item_count;
    valid = index < n;
    if (!valid) {
        return 0;
    }
    valid = (s32)list->items[index];
    if (!valid) {
        return 0;
    }
    i = index;
    if (i < n - 1) {
        p = (void **)(i * 4 + (u32)list + 0xC0);
    loop:
        p[0] = p[1];
        i++;
        p++;
        if (i < n - 1) {
            goto loop;
        }
    }
    m = list->item_count;
    list->item_count = m - 1;
    list->items[m] = NULL;
    return 1;
}
