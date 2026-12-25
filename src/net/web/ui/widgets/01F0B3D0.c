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

extern void assert_fail(char *arg0, s32 arg1);
extern s32 ui_list_box_file_name[];

/* Finds the index of a value in the array, or -1. */
s32 func_01F0B3D0(Type1 *arg0, s32 arg1) {
    s32 i;

    if (arg0->fCC > arg0->fC4) {
        assert_fail((char *)ui_list_box_file_name, 0x180);
    }
    if (arg0->fC8 > arg0->fC4) {
        assert_fail((char *)ui_list_box_file_name, 0x181);
    }
    for (i = 0; i < arg0->fC4; i++) {
        if (arg0->fC0[i] == arg1) {
            return i;
        }
    }
    return -1;
}
