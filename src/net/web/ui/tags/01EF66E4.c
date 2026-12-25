/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern void assert_fail(char *arg0, s32 arg1);
extern s32 D_0019CB38[];

/* Asserts that the widget's context has a renderer. */
void func_01EF66E4(void *widget) {
    u32 renderer;

    renderer = *(u32 *)((u8 *)widget + 0x80);
    renderer = *(u32 *)renderer;
    if (renderer == 0)
        assert_fail(D_0019CB38, 0x6C);
}
