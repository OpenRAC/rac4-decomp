/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_01EB7160(void *, u16, s32, void *, void *);
extern s32 func_01EA8BD0(u64, u64);

typedef struct __attribute__((packed)) P8 { u64 v; } P8;

/* Scans the table at arg0 for the first slot whose record matches arg1; writes its index to *arg2 (-2 until found). */
s32 func_01EB9720(void *arg0, void *arg1, u16 *arg2) {
    u64 buf[2];
    s32 x;
    u16 s1;
    s32 s3;
    u64 k0, k1;

    *arg2 = -2;
    if (arg0 == NULL) {
        return 2;
    }
    if (*(u16 *)((u8 *)arg0 + 0x19C) != 0) {
        s1 = 0;
        do {
            s3 = 0;
            func_01EB7160(arg0, s1, 0, buf, &x);
            k0 = ((P8 *)arg1)->v;
            func_01EA8BD0(((P8 *)buf)->v, k0);
            func_01EB7160(arg0, s1, 1, buf, &x);
            k1 = ((P8 *)((u8 *)arg1 + 8))->v;
            if (func_01EA8BD0(((P8 *)buf)->v, k1) != 0) {
                s3 = x == *(s32 *)((u8 *)arg1 + 0x14);
            }
            if (s3 != 0) {
                *arg2 = s1;
                return 0;
            }
            s1 = (s1 + 1) & 0xFFFF;
        } while (s1 < *(u16 *)((u8 *)arg0 + 0x19C));
    }
    return 0;
}
