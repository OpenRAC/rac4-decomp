/* cflags: -fno-opt-stack */
#include "common.h"

extern float func_00135770(float x);
extern char D_001A3BA0[];

typedef struct Type1 {
    u16 f0;
    char f2[13];
    u8 unkF[0x19];
    s64 f28;
    s64 f30;
    u16 f38;
    u16 f3A;
    u16 f3C;
    u16 f3E;
    u16 f40;
    u8 unk42[6];
    s64 f48;
    s64 f50;
    s64 f58;
    s64 f60;
    u16 f68;
    u16 f6A;
} Type1;

/* Returns 0x181A for null p; else stores 4, string D_001A3BA0, constants and f68 = func_00135770(145/160), f6A = f68 * 160 - 145. */
s32 func_001510E8__pal(Type1 *p) {
    if (p == 0) {
        return 0x181A;
    }
    p->f0 = 4;
    __builtin_memcpy(p->f2, D_001A3BA0, 13);
    p->f28 = 100;
    p->f30 = 3000;
    p->f38 = 8000;
    p->f50 = 64;
    p->f58 = 64;
    p->f60 = 64;
    p->f3A = 16;
    p->f3C = 160;
    p->f48 = 3200;
    p->f68 = (s32)func_00135770(145.0f / 160.0f);
    p->f3E = 1;
    p->f40 = 1;
    p->f6A = p->f68 * 160 - 145;
    return 0;
}
