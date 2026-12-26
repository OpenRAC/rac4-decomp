/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 libc_strlen(s32);
s32 assert_fail(void *, s32);
extern s32 str_svtag_cpp[];

/* Returns the widget's name string at offset 0x38, asserting that it is not empty. */
s32 ui_widget_get_name(s32 widget) {
    s32 name;

    name = widget + 0x38;
    if (libc_strlen(name) == 0) {
        assert_fail(str_svtag_cpp, 0x12E);
    }
    return name;
}
