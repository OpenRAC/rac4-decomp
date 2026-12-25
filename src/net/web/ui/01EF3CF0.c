/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(void *, s32);
extern s32 web_get_heap(void);
extern void func_01EF0550(s32, s32);
extern char D_0019C7B8[];
/* Base widget cleanup: frees the widget's context block. */
void func_01EF3CF0(u8 *widget) {
    if (*(s32 *)(widget + 0x80) == 0) {
        assert_fail(D_0019C7B8, 0xE7);
    }
    func_01EF0550(web_get_heap(), *(s32 *)(widget + 0x80));
}
