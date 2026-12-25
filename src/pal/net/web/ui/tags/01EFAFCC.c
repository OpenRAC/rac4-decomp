/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_text_layout.h"
#include "names/pal/net.h"
extern char D_0019D240[];
#include "network_diagnostic.h"
extern void func_01EFA118__pal(void *, s8, s32);

/* Advances to the next text line when the saved column exceeds the current line. */
void func_01EFAFCC__pal(NetTextContext *a0)
{
    s32 v = a0->fE0;
    s32 a1;
    s32 v1;

    a0->fD4 = v;
    if (v < 0)
        assert_fail(D_0019D240, 0x60F);
    a1 = a0->fF4;
    if (a0->f118[a1].f2 < a0->fE0) {
        if (a1 == (s32)((u32)a0->fF0 + (u32)a0->f100 - 1U)) {
            func_01EFA118__pal(a0, 0x7F, 1);
            return;
        }
        v1 = a1 + 1;
        a0->fF4 = v1;
        if (v1 >= a0->fBC)
            assert_fail(D_0019D240, 0x61A);
        func_01EFAA2C(a0, (s32)a0->f80->f0);
    }
}
