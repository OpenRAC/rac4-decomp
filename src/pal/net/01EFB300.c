/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "pal/net_text_layout.h"
extern s32 func_01EFA604(NetTextContext *, u8 *, s32 *);
extern s32 func_01EFB44C(NetTextContext *, u8 *, s32);

/* Resets the text state, finds the cursor line and updates its location. */
void func_01EFB300__pal(NetTextContext *arg0)
{
    s32 t;
    s32 h;

    func_01EFB38C(arg0);
    func_01EFA604(arg0, arg0->fB4, &arg0->fCC);
    t = func_01EFB44C(arg0, arg0->fB4, arg0->fD4);
    h = arg0->fF0;
    arg0->fF4 = t;
    if (t < h) {
        s32 cursor = t;
    again:
        t = h - 1;
        if (cursor < t) {
            h = t;
            goto again;
        }
        arg0->fF0 = t;
    }
    func_01EFAA2C(arg0, (s32)arg0->f80->f0);
}
