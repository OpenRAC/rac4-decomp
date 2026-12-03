/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01ED8588(s32 arg0);
extern void func_01ED8630(void *, void *, s32);
extern s32 D_00199180[];
extern s32 D_001994A8[];

typedef struct { u32 lo; u32 hi; } Pair;
extern s32 func_01ED8BF0(void *, Pair);

/* Walks the slot bits of arg0 through the handler tables until the 0xFFFF end marker; returns -0x15 on a bad step. */
s32 func_01ED8D40(void *arg0, s32 arg1, s32 arg2) {
    s32 *s1;
    s32 idx;
    Pair sp;

    if (arg0 == NULL) {
        return -0x15;
    }
    if (arg1 == 0) {
        return -0x15;
    }
    if (arg2 == 0) {
        return -0x15;
    }
    s1 = (s32 *)arg0;
    if (s1[1] != ((s32 (*)(s32))D_001994A8[13])(arg1)) {
        return -0x15;
    }
    while ((idx = func_01ED8588((s32)arg0)) != 0xFFFF) {
        sp = ((Pair (*)(s32, s32, s32))D_001994A8[3])(arg1, idx, arg2);
        if (sp.lo != 0) {
            func_01ED8630(arg0, &sp, 0);
            continue;
        }
        sp = ((Pair (*)(s32, s32, s32))D_00199180[2])(s1[1], idx, 0);
        if (func_01ED8BF0(arg0, sp) == 0) {
            return -0x15;
        }
        s1[3] = s1[3] & ~(1 << idx);
    }
    return 0;
}
