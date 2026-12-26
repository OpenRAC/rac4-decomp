/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern s32 urischeme_mgr_find_idle_handler(s32 a0, s32 key);

/* Look the object up and let its vtable's +0xC entry run with the three
   arguments; the looked-up object is the result. */
s32 urischeme_mgr_start_request(s32 a0, s32 *obj, s32 a2, s32 a3)
{
    s32 **p = (s32 **)urischeme_mgr_find_idle_handler(a0, *obj);
    s32 **vt;

    if (p != 0) {
        vt = *p;
        vt = (s32 **)vt[3];
        ((s32 (*)(s32 **, s32 *, s32, s32))vt)(p, obj, a2, a3);
    }
    return (s32)p;
}
