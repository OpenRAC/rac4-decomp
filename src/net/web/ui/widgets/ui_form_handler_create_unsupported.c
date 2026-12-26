/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 assert_fail(void *, s32);
extern s32 ui_form_handler_file_name_view[];
#define D_0019E5D8 (D_0019E5D8_[0])

/* Raises an assertion at line 0x3D. */
void ui_form_handler_create_unsupported(void) {
    assert_fail(&ui_form_handler_file_name, 0x3D);
}
