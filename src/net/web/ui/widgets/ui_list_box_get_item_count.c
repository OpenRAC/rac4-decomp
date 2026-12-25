/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC4];
    s32 fC4;
    char _pC8[0x4];
    s32 fCC;
};

s32 assert_fail(void *, s32);
extern s32 ui_list_box_file_name[];

/* Returns the number of items in a list box. */
s32 ui_list_box_get_item_count(Type1 *list) {
    if (list->fCC > list->fC4) {
        assert_fail(ui_list_box_file_name, 0x113);
    }
    if (list->fCC < 0) {
        assert_fail(ui_list_box_file_name, 0x114);
    }
    return list->fCC;
}
