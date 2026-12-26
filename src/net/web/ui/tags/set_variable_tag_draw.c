/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(char *arg0, s32 arg1);
extern s32 str_set_variable_tag_cpp[];

/* Asserts that the widget's context has a renderer. */
void set_variable_tag_draw(void *widget) {
    u32 renderer;

    renderer = *(u32 *)((u8 *)widget + 0x80);
    renderer = *(u32 *)renderer;
    if (renderer == 0)
        assert_fail(str_set_variable_tag_cpp, 0x6C);
}
