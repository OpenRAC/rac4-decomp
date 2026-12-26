/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBoxTag ListBoxTag;
struct ListBoxTag {
    char _p0[0x254];
    s32 max_visible_items;
    s32 item_count;
    char _p25C[0x4];
    s32 first_visible;
};

s32 assert_fail(void *, s32);
extern s32 str_list_box_tag_cpp[];

/* Returns the scroll position as a fraction of the smaller of the item and visible counts, or 0. */
f32 ui_list_get_scroll_fraction(ListBoxTag *list) {
    s32 n = list->item_count;
    s32 m = list->max_visible_items;

    if (m < n) {
        n = m;
    }
    if (list->first_visible < 0) {
        assert_fail(str_list_box_tag_cpp, 0x2C5);
    }
    if (list->first_visible <= 0) {
        return 0.0f;
    }
    return (f32)list->first_visible / (f32)n;
}
