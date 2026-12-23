/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void *func_0011A518(void *, s32, s32);
extern s32 func_L00_0052D158(u8 *dst, u8 *src, s32 nsec, s32 sec);

typedef struct { s32 f0; s32 f4; s32 f8; } T12;
typedef struct { s32 f0; s32 f4; T12 f8; } Type2;

/* Fills a zeroed 0x14-byte block from an optional record, calls the helper and copies the result back. */
T12 *func_L00_00520B18(T12 *arg0, T12 *arg1, s32 arg2, s32 arg3) {
    Type2 a;

    func_0011A518(&a, 0, 0x14);
    if (arg0 != 0) {
        if (arg1 != 0) {
            a.f8 = *arg1;
        }
        if (func_L00_0052D158((u8 *)&a, (u8 *)&a, arg3, arg2) == 0) {
            *arg0 = a.f8;
            return arg0;
        }
    }
    return 0;
}
