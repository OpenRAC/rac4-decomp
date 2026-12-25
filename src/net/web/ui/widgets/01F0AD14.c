/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 assert_fail(void *, s32);
extern s32 D_0019E698_[];
#define D_0019E698 (D_0019E698_[0])

/* Raises an assertion at line 0x70. */
void func_01F0AD14(void) {
    assert_fail(&ui_list_box_file_name, 0x70);
}
