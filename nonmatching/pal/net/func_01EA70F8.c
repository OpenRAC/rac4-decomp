/* cflags: @ee296 -O2 -G0 */
/*
 * PAL near match. Stock verdict: BYTES 1/208 (1 words differ).
 * Positional PAL relocation audit: 4/4 references agree in both carriers.
 * The branch at +0x70 is likely in this build. Its target and delay-slot content agree with
 * PAL.
 * Copy mode needs scratch storage for the unread ring bytes. Some legacy callers carry the
 * queue and scratch pointers as address words.
 * Additional whole-file optimization, scheduling, EE29 and EE32 profile checks did not improve the retained branch difference.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EA70F8__pal nonmatching/pal/net/func_01EA70F8.c --diff
 */
#include "net_transfer_record.h"

extern s32 func_01EA6D50(void *object);
extern s32 func_01EA6EC0(NetTransferQueue *, u8 *, u32);
extern s32 func_01EA6FD0(u8 *, void *, u32);
extern s32 func_01EA71C8(void *object, s32 *out);

s32 func_01EA70F8__pal(NetTransferQueue *arg0, s32 arg1, u8 *arg2) {
    s32 sp0 = 0;
    s32 r;

    if (arg0 == 0) {
        return 2;
    }
    if (arg1 != 0 && arg2 == 0) {
        return 2;
    }
    if (arg0->f0 == 0) {
        goto zero;
    }
    r = func_01EA71C8(arg0, &sp0);
    if (r != 0) {
        return r;
    }
    if (sp0 == 0) {
        arg0->f0 = 0;
        arg0->f4 = 0;
        goto zero;
    }
    if (arg1 != 1) {
        goto zero;
    }
    r = func_01EA6FD0(arg2, arg0, sp0);
    if (r != 0) {
        return r;
    }
    r = func_01EA6D50(arg0);
    if (r != 0) {
        return r;
    }
    r = func_01EA6EC0(arg0, arg2, sp0);
    if (r != 0) {
        return r;
    }
zero:
    return 0;
}
