/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern void func_L00_0052BFD8(void *, void *, s32 *);

typedef struct { s32 f0; s32 f4; s32 f8; } T12;
typedef struct { s32 f0; s32 f4; T12 f8; s32 f14; s32 f18; s32 f1C; } Type2;

/* Copies two optional 12-byte records into zeroed 0x14-byte blocks, then calls the helper and returns its output. */
s32 func_L00_00520BC8(T12 *arg0, T12 *arg1) {
    Type2 a;
    Type2 b;
    s32 out;

    func_0011A518(&a, 0, 0x14);
    func_0011A518(&b, 0, 0x14);
    if (arg0 != 0) {
        a.f8 = *arg0;
    }
    if (arg1 != 0) {
        b.f8 = *arg1;
    }
    func_L00_0052BFD8(&a, &b, &out);
    return out;
}
