/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_01EE7C34(s32 a0);
extern s32 func_01EF2CC4(void);

/* Call a virtual method on each registered object until one fails. */
void func_01EEF358(s32 a0, s32 a1) {
    s32 i;
    s32 r;
    s32 *p;
    s32 *q;

    i = 0;
    r = func_01EE7C34(a1);
    p = (s32 *)func_01EF2CC4();
    if (r != 0 && *p != 0) {
        q = p;
        do {
            s32 *o = (s32 *)*q;
            q++;
            i++;
            r = ((s32 (*)(s32 *, s32))((s32 *)*o)[0x10 / 4])(o, a1);
        } while (i < 0x80 && r != 0 && *q != 0);
    }
}
