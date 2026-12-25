/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xC0];
    s32 *fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
};

extern s32 ui_list_box_file_name[];
extern void assert_fail(void *, s32);

/* Checks the index against the count and returns the table entry at that index. */
s32 func_01F0B7E4(Type1 *arg0, s32 arg1) {
    if (arg0->fCC > arg0->fC4) {
        assert_fail(&ui_list_box_file_name, 0x219);
    }
    if (arg1 < 0 || arg1 >= arg0->fCC) {
        assert_fail(&ui_list_box_file_name, 0x21A);
    }
    if (arg0->fC0[arg1] == 0) {
        assert_fail(&ui_list_box_file_name, 0x21B);
    }
    return arg0->fC0[arg1];
}
