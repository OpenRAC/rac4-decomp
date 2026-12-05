/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern void func_001203C0(void *a, u32 n, u32 es, void *cmp);
extern u32 func_01EDA958(s32 arg0, u16 *arg1, u16 arg2);
extern s32 func_01EDA9D0(u16 *, u16 *);

/* Collects arg1 and the zero-terminated u16 varargs into a table, sorts it and passes it on. */
void func_01EDA9E0(s32 arg0, u16 arg1, ...) {
    u16 buf[0x21];
    u16 n;
    u64 *ap;
    u64 *p;

    n = 1;
    func_0011A518(buf, 0, 0x42);
    ap = (u64 *)((char *)__builtin_next_arg(arg1) - 48);
    buf[0] = arg1;
    if ((buf[1] = *(u16 *)ap++) != 0) {
        do {
            n++;
            if (n >= 0x20) {
                break;
            }
            p = ap;
            ap++;
        } while ((buf[n] = *(u16 *)p) != 0);
    }
    func_001203C0(buf, n, 2, func_01EDA9D0);
    func_01EDA958(arg0, buf, n);
}
