/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 assert_fail(void *, s32);
extern s32 D_0019E5D8_[];
#define D_0019E5D8 (D_0019E5D8_[0])

/* Raises an assertion at line 0x3D. */
void func_01F0A430(void) {
    assert_fail(&ui_form_handler_file_name, 0x3D);
}
