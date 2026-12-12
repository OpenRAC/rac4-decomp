#include "common.h"

extern s32 func_0070C410(s32);
extern s32 func_L00_0070C4D0(s32 a0, s32 a1, s32 a2);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
} Type1;

typedef struct {
    u8 f0;
    s32 f4;
    s32 f8;
} Type2;

typedef struct {
    s32 f0[0x46];
    Type2 f118[0x46];
} Type3;

typedef struct {
    u8 f0;
    u8 pad1[7];
    s32 f8;
    s32 fC;
    s32 f10;
} Type4;

extern const Type1 D_004B7210[];
extern Type4 D_003F3F78[];

// Record an option request and update its shared group when present.
s32 func_L00_0070CC40(Type3 *a0, s32 a1, s32 a2, s32 a3)
{
    s32 i = func_0070C410(a1);
    s32 result;

    a0->f118[i].f0 = 1;
    a0->f118[i].f4 = a2;
    a0->f118[i].f8 = a3;
    result = 1;

    if (D_004B7210[i].fC != 0) {
        s32 group = D_004B7210[i].f4;
        s8 *base;
        s8 *b8;
        s8 *b10;
        s32 offset;
        s32 *mask;

        if (D_003F3F78[group].f0 != 0) {
            if (a2 != 2 || D_003F3F78[group].fC != a2) {
                result = 0;
            }
        } else {
            D_003F3F78[group].f0 = result;
            D_003F3F78[group].fC = a2;
            D_003F3F78[group].f8 = 0;
        }

        base = (s8 *)D_003F3F78;
        b8 = base + 8;
        b10 = base + 0x10;
        offset = group * 0x14;
        mask = (s32 *)(b8 + offset);
        *mask |= D_004B7210[a1].f8;
        func_L00_0070C4D0(a1, (s32)(b10 + offset), a3);
    }

    return result;
}
