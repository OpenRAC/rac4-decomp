/* Not matching yet: BYTES 14/240 (tools/try_func.py func_L00_00775778 --diff). Not part of the build. */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char pad[8];
    s32 f8;
    char pad2[0x14];
    s32 f20;
};

extern s32 func_15DB80(s32 a0, s32 a1);
extern s32 func_L00_007755B0(s32 a0, s32 a1);
extern Type1 *func_L00_007755C0(Type1 *arg0, s32 arg1, s32 arg2);
extern void func_L00_00775868(Type1 *arg0);

static inline u32 align_up(u32 v, u32 a) {
    u32 r = v % a;
    if (r != 0) {
        v += a - r;
    }
    return v;
}

void *func_L00_00775778(Type1 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 a; s32 size, size2;
    a = align_up((u32)arg0 + 0x34, 4);
    size = func_L00_007755B0(a, arg2);
    arg0->f8 = (s32)func_L00_007755C0((Type1 *)func_15DB80(0x10, a), size, arg2);
    a = align_up(a + size, 4);
    size2 = func_L00_007755B0(a, arg3);
    arg0->f20 = (s32)func_L00_007755C0((Type1 *)func_15DB80(0x10, a), size2, arg3);
    func_L00_00775868(arg0);
    return arg0;
}
