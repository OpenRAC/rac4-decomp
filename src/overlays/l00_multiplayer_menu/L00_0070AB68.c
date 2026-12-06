#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_0011D9A8(void *p, const char *fmt, ...);
extern s32 func_L00_005C9F50(s32);
extern void func_L00_0070AED0(void);
extern const char D_00220A68[];
extern s8 D_003F3E78[];

typedef struct {
    s8 f0[0x3C];
    s32 *f3C;
} Type1;

extern Type1 *D_002233A4;
s32 D_00220A44 = 0x73;
s32 D_00220A48 = -1;
s32 D_00220A50 = 0;
s32 D_00220A54 = 0;
s32 D_00220A58 = 0;
s8 D_00220A5D = 0;

static inline u8 sel_valid(void)
{
    if (D_00220A48 == -1) {
        return 0;
    }
    return D_00220A44 != -1;
}

/* Parses a matching menu response, records its three values, and formats the result message. */
s32 func_L00_0070AB68(s32 arg0, s32 *arg1)
{
    s32 ret = 2;
    s32 one = 1;
    s32 *p;
    s32 none;
    s32 f0;
    s32 f4;
    s32 f8;

    if (arg0 == one) {
        func_L00_0070AED0();
    } else {
        p = D_002233A4->f3C;
        none = -1;
        if (*p != none && sel_valid() && arg1[2] == D_00220A48) {
            if (func_0011D9A8((u8 *)arg1 + 0x1B, D_00220A68, &f0, &f4, &f8) == 3) {
                D_00220A48 = none;
                D_00220A44 = none;
                D_00220A50 = f8;
                D_00220A58 = f0;
                D_00220A54 = f4;
                D_00220A5D = one;
                ret = 0;
                func_0011D920(D_003F3E78, (s8 *)func_L00_005C9F50(0x3449), (s8 *)arg1 + 0x36);
            }
        }
    }
    return ret;
}
