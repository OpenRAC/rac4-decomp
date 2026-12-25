/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC8];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
};

void assert_fail(char *, s32);
void *func_01EEE39C(void);
extern s32 ui_list_box_file_name[];
extern char D_0019E6C8[];

/* Moves the list box selection up (-1) or down (1), wrapping at the ends and scrolling to keep
   it visible; plays a sound when it changes. */
void func_01F0B1D0(Type1 *list, s32 direction) {
    s32 old_selected;
    s32 top_row;
    s32 item_count;

    if (list->fD0 < list->fD4) {
        assert_fail((char *)ui_list_box_file_name, 0x141);
    }
    if (list->fD0 >= (list->fD4 + list->fC8)) {
        assert_fail((char *)ui_list_box_file_name, 0x142);
    }
    item_count = list->fCC;
    if (item_count != 0) {
        old_selected = list->fD0;
        top_row = list->fD4;
        switch (direction) {
        case -1:
            if (old_selected == direction) {
                list->fD0 = item_count - 1;
            } else {
                s32 hi = (old_selected + direction + item_count) % item_count;
                list->fD0 = hi;
                if (hi < top_row) {
                    list->fD4 = hi;
                } else {
                    s32 c8 = list->fC8;
                    if (hi >= top_row + c8) {
                        list->fD4 = top_row + (item_count - c8);
                    }
                }
            }
            break;
        case 1:
            if (old_selected == -1) {
                list->fD0 = 0;
            } else {
                s32 hi = (old_selected + direction + item_count) % item_count;
                list->fD0 = hi;
                if (hi < top_row) {
                    list->fD4 = hi;
                } else if (hi >= top_row + list->fC8) {
                    list->fD4 = top_row + direction;
                }
            }
            break;
        }
        if (list->fD0 < list->fD4) {
            assert_fail((char *)ui_list_box_file_name, 0x175);
        }
        if (list->fD0 >= list->fCC) {
            assert_fail((char *)ui_list_box_file_name, 0x176);
        }
        if (list->fD0 >= (list->fD4 + list->fC8)) {
            assert_fail((char *)ui_list_box_file_name, 0x177);
        }
        if (old_selected != list->fD0) {
            void *t = func_01EEE39C();
            (*(void (**)(void *, s32, void *))(*(u32 *)t + 0xC))(t, 5, D_0019E6C8);
        }
    }
}
