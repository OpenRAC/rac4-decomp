/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x254];
    s32 max_visible_items;
    s32 item_count;
    s32 selected_index;
    s32 first_visible;
} ListBoxTag;

extern char str_list_box_tag_cpp[];
extern char list_box_tag_empty_text[];
extern s32 web_get_sound(void);
extern void assert_fail(char *arg0, s32 arg1);

/* Moves the ring cursor by dir (-1 or 1) with wrap-around, keeps the window around it, and notifies when it moved. */
void list_box_tag_move_selection(ListBoxTag *r, s32 dir)
{
    s32 old;
    s32 cur;
    s32 start;
    s32 size;
    s32 obj;

    if (r->item_count == 0) {
        return;
    }
    old = r->selected_index;
    if (old < r->first_visible) {
        assert_fail(str_list_box_tag_cpp, 0x1C3);
    }
    if (r->selected_index >= r->first_visible + r->max_visible_items) {
        assert_fail(str_list_box_tag_cpp, 0x1C4);
    }
    cur = r->selected_index;
    start = r->first_visible;
    switch (dir) {
    case -1:
        size = r->item_count;
        if (cur == -1) {
            r->selected_index = size - 1;
        } else {
            s32 n = (cur + dir + size) % size;
            r->selected_index = n;
            if (n < start) {
                r->first_visible = n;
            } else if (n >= start + r->max_visible_items) {
                r->first_visible = start + (size - r->max_visible_items);
            }
        }
        break;
    case 1:
        if (cur == -1) {
            r->selected_index = 0;
        } else {
            s32 n;
            size = r->item_count;
            n = (cur + dir + size) % size;
            r->selected_index = n;
            if (n < start) {
                r->first_visible = n;
            } else if (n >= start + r->max_visible_items) {
                r->first_visible = start + dir;
            }
        }
        break;
    }
    if (r->selected_index < r->first_visible) {
        assert_fail(str_list_box_tag_cpp, 0x1EF);
    }
    if (r->selected_index >= r->first_visible + r->max_visible_items) {
        assert_fail(str_list_box_tag_cpp, 0x1F0);
    }
    if (old != r->selected_index) {
        obj = web_get_sound();
        ((void (*)(s32, s32, char *))(*(s32 **)obj)[3])(obj, 5, list_box_tag_empty_text);
    }
}
