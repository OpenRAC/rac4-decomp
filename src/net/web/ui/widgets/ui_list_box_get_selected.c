/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC4];
    s32 fC4;
    char _pC8[0x4];
    s32 fCC;
    s32 fD0;
};

void assert_fail(void *, s32);
extern s32 ui_list_box_file_name;

/* Returns the selected item index of a list box. */
s32 ui_list_box_get_selected(Type1 *list) {
    if (list->fCC > list->fC4) {
        assert_fail(&ui_list_box_file_name, 0x190);
    }
    if ((list->fD0 >= list->fCC) && (list->fCC != 0)) {
        assert_fail(&ui_list_box_file_name, 0x191);
    }
    return list->fD0;
}
