/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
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

s32 assert_fail(void *, s32);
extern s32 ui_list_box_file_name;

/* Selects item `index` of a list box. Returns 1. */
s32 ui_list_box_set_selected(Type1 *list, s32 index) {
    if (list->fCC > list->fC4) {
        assert_fail(&ui_list_box_file_name, 0x137);
    }
    if ((index < 0) || (index >= list->fCC)) {
        assert_fail(&ui_list_box_file_name, 0x138);
    }
    list->fD0 = index;
    return 1;
}
