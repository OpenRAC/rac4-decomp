/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 assert_fail(void *, s32);
extern s32 ui_form_field_file_name[];

/* Returns a form field's name string; a missing one asserts. */
s32 ui_form_field_get_name(s32 *field) {
    if (*field == 0) {
        assert_fail(ui_form_field_file_name, 0x30);
    }
    return *field;
}
