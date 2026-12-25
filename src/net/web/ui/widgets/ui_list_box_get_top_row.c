/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC4];
    s32 fC4;
    s32 fC8;
    s32 fCC;
    char _pD0[0x4];
    s32 fD4;
};

void assert_fail(void *, s32);
extern s32 ui_list_box_file_name;

/* Returns the first visible row of a list box. */
s32 ui_list_box_get_top_row(Type1 *list) {
    s32 temp_a1;
    s32 temp_v0;

    if (list->fCC > list->fC4) {
        assert_fail(&ui_list_box_file_name, 0x202);
    }
    temp_v0 = list->fC8;
    temp_a1 = list->fD4;
    if (temp_v0 < list->fCC) {
        if ((list->fCC - temp_v0) < temp_a1) {
            assert_fail(&ui_list_box_file_name, 0x205);
        }
    } else if (temp_a1 >= list->fCC) {
        assert_fail(&ui_list_box_file_name, 0x209);
    }
    return list->fD4;
}
