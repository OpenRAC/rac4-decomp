/* Not matching yet: BYTES 14/372 (4 words differ) (tools/try_func.py func_01EB9990 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 pad0[0x24];
    u16 f24;
    u8 pad26[0xE];
    u16 f34;
    u8 pad36[0x1A];
} Type1;

typedef struct {
    u8 pad0[0x184];
    Type1 *f184;
    u8 pad188[0x5C];
    u8 f1E4;
} Type2;

typedef struct {
    u16 f0;
    u8 pad2[2];
    u8 f4[8];
    u8 fC[8];
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1A;
    u16 f1C;
    u16 f1E;
    u8 pad20[2];
    u8 f22;
    u8 pad23;
} Type3;

extern void func_01EB9880(void *, s32 *, u16 *);
extern void *func_0011A518(void *, s32, u32);
extern u16 func_01EB8E98(s32, s32);
extern s32 func_01EB7220(Type2 *, s32, void *, void *);
extern s32 func_01EB7160(Type2 *, s32, s32, void *, void *);

/* Fills in a peer's description: its number, the last active peer, its ports and its two addresses. */
s32 func_01EB9990(Type2 *arg0, u16 arg1, Type3 *arg2) {
    u8 first[16];
    u8 second[16];
    u16 last = 0xFFFE;
    s32 status = 0;
    s32 first_port;
    s32 second_port;
    s32 ret;
    Type1 *peer;
    u8 count;

    func_01EB9880(arg0, &status, &last);
    func_0011A518(arg2, 0, sizeof(Type3));
    arg2->f0 = func_01EB8E98(0, sizeof(Type3));
    arg2->f18 = arg1;
    arg2->f1A = last;
    peer = (Type1 *)(arg1 * sizeof(Type1) + (u32)arg0->f184);
    count = arg0->f1E4;
    arg2->f1C = peer->f34;
    arg2->f1E = peer->f24;
    arg2->f22 = count;
    if (arg1 == last) {
        ret = func_01EB7220(arg0, 0, first, &first_port);
        if (ret != 0) {
            return ret;
        }
        ret = func_01EB7220(arg0, 1, second, &second_port);
        if (ret != 0) {
            return ret;
        }
    } else {
        ret = func_01EB7160(arg0, arg1, 0, first, &first_port);
        if (ret != 0) {
            return ret;
        }
        ret = func_01EB7160(arg0, arg1, 1, second, &second_port);
        if (ret != 0) {
            return ret;
        }
    }
    __builtin_memcpy(arg2->f4, first, 8);
    __builtin_memcpy(arg2->fC, second, 8);
    arg2->f14 = first_port;
    arg2->f16 = second_port;
    return ret;
}
