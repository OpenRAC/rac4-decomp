/* cflags: @ee296 -Os -G0 */
#include "pal/net_text_layout.h"

extern void func_01EFA118__pal(void *, s8, s32);

void func_01EFB098__pal(NetTextContext *o) {
    s32 idx = o->fF4;
    NetTextLine *t = o->f118;
    s32 val = o->fE4;
    o->fD4 = val;
    if (val < t[idx].f0) {
        if (idx > 0) {
            if (idx == o->fF0) {
                func_01EFA118__pal(o, -0x7F, 1);
                return;
            } else {
                o->fF4 = idx - 1;
                func_01EFAA2C(o, (s32)o->f80->f0);
                return;
            }
        }
    } else {
        func_01EFAA2C(o, (s32)o->f80->f0);
    }
}
