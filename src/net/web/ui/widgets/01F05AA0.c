/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(const char *, s32);
extern s32 D_0019E200[];

/* Checks the bounds of the index against the count and stores it; 0 if the count is zero. */
s32 func_01F05AA0(void *list, s32 index) {
    u8 *a = (u8 *)list;

    if (*(s32 *)(a + 0x258) == 0) {
        return 0;
    }
    if (*(s32 *)(a + 0x250) >= 0x65) {
        assert_fail((const char *)D_0019E200, 0x1B3);
    }
    if (*(s32 *)(a + 0x258) > *(s32 *)(a + 0x250)) {
        assert_fail((const char *)D_0019E200, 0x1B4);
    }
    if (index < 0 || index >= *(s32 *)(a + 0x258)) {
        assert_fail((const char *)D_0019E200, 0x1B5);
    }
    *(s32 *)(a + 0x25C) = index;
    return 1;
}
