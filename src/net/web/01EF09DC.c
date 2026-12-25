/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(const char *, s32);
extern char D_0019C588[];

/* Logs when the counter is not positive or the entry is empty, then returns the table entry for the current counter. */
char *func_01EF09DC(char *arg0) {
    if (*(s32 *)(arg0 + 0x2020) <= 0) {
        assert_fail(D_0019C588, 0x97);
    }
    if ((arg0 + *(s32 *)(arg0 + 0x2020) * 0x101)[-0x101] == 0) {
        assert_fail(D_0019C588, 0x98);
    }
    return arg0 + *(s32 *)(arg0 + 0x2020) * 0x101 - 0x101;
}
