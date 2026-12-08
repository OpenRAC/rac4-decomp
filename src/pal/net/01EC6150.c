/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"

extern s32 func_01EA9850(u8 *, u16 *);
extern s32 func_01EC51F8(u32);

/* Updates the session state and notifies the callback when present. */
s32 func_01EC6150__pal(NetSession *p, s32 unused, u8 *data, u32 size)
{
    u16 id;
    u32 handle;
    u32 one = 1;
    s32 ret = 0xCB20;
    if (one < size) {
        func_01EA9850(data, &id);
        p->f78 = id;
        if (p->f6C != 0)
            goto state;
        p->f78 = one;
state:
        p->f8 = 8;
        if (p->fA4 != 0) {
            handle = p->f0;
            p->fA4(p->fA0, 1, p->f64, p->f78, 0);
            if (func_01EC51F8(handle) == 0) {
                ret = 0xCB23;
                goto out;
            }
        }
        ret = 0;
    }
out:
    return ret;
}
