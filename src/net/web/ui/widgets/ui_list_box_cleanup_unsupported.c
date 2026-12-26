/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 assert_fail(void *, s32);
extern s32 ui_list_box_file_name_view[];
#define D_0019E698 (D_0019E698_[0])

/* Raises an assertion at line 0x70. */
void ui_list_box_cleanup_unsupported(void) {
    assert_fail(&ui_list_box_file_name, 0x70);
}
