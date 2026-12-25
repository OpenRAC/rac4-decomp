/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_01EE7C34(s32 a0);
extern s32 func_01EF2CC4(void);

/* Updates the page's elements, then calls each element factory's per-frame method on it until
   one fails. */
/* Call a virtual method on each registered object until one fails. */
void func_01EEF358(s32 a0, s32 page) {
    s32 i;
    s32 keep_going;
    s32 *p;
    s32 *q;

    i = 0;
    keep_going = func_01EE7C34(page);
    p = (s32 *)func_01EF2CC4();
    if (keep_going != 0 && *p != 0) {
        q = p;
        do {
            s32 *o = (s32 *)*q;
            q++;
            i++;
            keep_going = ((s32 (*)(s32 *, s32))((s32 *)*o)[0x10 / 4])(o, page);
        } while (i < 0x80 && keep_going != 0 && *q != 0);
    }
}
