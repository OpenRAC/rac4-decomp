/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Type2 Type2;
typedef struct Type3 Type3;

struct Type3 {
    char _p0[0xC];
    void (*fC)(Type2 *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
};

struct Type2 {
    Type3 *f0;
};

typedef struct Type1 {
    char _p0[0x4];
    s32 f4;
    s32 f8;
    char _pC[0xC];
    f32 f18;
    char _p1C[0xE8];
    f32 f104;
    f32 f108;
    char _p10C[0x20];
    s32 f12C;
    char _p130[0x8];
    s32 f138;
    char _p13C[0x28];
    f32 f164;
    char _p168[0x8];
    f32 f170;
} Type1;

/* If a2 is set, calls vtable slot 0xC of a1 with f4, f138 or f12C (by f8), 0, f104, f108 + f170, f104, that + f164, f18 and 2.0. */
void func_01EFACA0(Type1 *a0, Type2 *a1, s32 a2) {
    s32 c;
    f32 y;

    if (a2 != 0) {
        if (a0->f8 != 0) {
            c = a0->f138;
        } else {
            c = a0->f12C;
        }
        y = a0->f108 + a0->f170;
        a1->f0->fC(a1, a0->f4, c, 0, a0->f104, y, a0->f104, y + a0->f164, a0->f18, 2.0f);
    }
}
