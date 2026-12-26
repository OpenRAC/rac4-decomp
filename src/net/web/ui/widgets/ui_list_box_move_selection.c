/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct ListBox ListBox;
struct ListBox {
    char _p0[0xC8];
    s32 max_visible_rows;
    s32 item_count;
    s32 selected_index;
    s32 top_row;
};

void assert_fail(char *, s32);
void *web_get_sound(void);
extern s32 ui_list_box_file_name[];
extern char ui_list_box_empty_argument[];

/* Moves the list box selection up (-1) or down (1), wrapping at the ends and scrolling to keep
   it visible; plays a sound when it changes. */
void ui_list_box_move_selection(ListBox *list, s32 direction) {
    s32 old_selected;
    s32 top_row;
    s32 item_count;

    if (list->selected_index < list->top_row) {
        assert_fail((char *)ui_list_box_file_name, 0x141);
    }
    if (list->selected_index >= (list->top_row + list->max_visible_rows)) {
        assert_fail((char *)ui_list_box_file_name, 0x142);
    }
    item_count = list->item_count;
    if (item_count != 0) {
        old_selected = list->selected_index;
        top_row = list->top_row;
        switch (direction) {
        case -1:
            if (old_selected == direction) {
                list->selected_index = item_count - 1;
            } else {
                s32 hi = (old_selected + direction + item_count) % item_count;
                list->selected_index = hi;
                if (hi < top_row) {
                    list->top_row = hi;
                } else {
                    s32 c8 = list->max_visible_rows;
                    if (hi >= top_row + c8) {
                        list->top_row = top_row + (item_count - c8);
                    }
                }
            }
            break;
        case 1:
            if (old_selected == -1) {
                list->selected_index = 0;
            } else {
                s32 hi = (old_selected + direction + item_count) % item_count;
                list->selected_index = hi;
                if (hi < top_row) {
                    list->top_row = hi;
                } else if (hi >= top_row + list->max_visible_rows) {
                    list->top_row = top_row + direction;
                }
            }
            break;
        }
        if (list->selected_index < list->top_row) {
            assert_fail((char *)ui_list_box_file_name, 0x175);
        }
        if (list->selected_index >= list->item_count) {
            assert_fail((char *)ui_list_box_file_name, 0x176);
        }
        if (list->selected_index >= (list->top_row + list->max_visible_rows)) {
            assert_fail((char *)ui_list_box_file_name, 0x177);
        }
        if (old_selected != list->selected_index) {
            void *t = web_get_sound();
            (*(void (**)(void *, s32, void *))(*(u32 *)t + 0xC))(t, 5, ui_list_box_empty_argument);
        }
    }
}
