/*
 * BYTES 7/148. Bind both lookups to the resident function's Level 41 copy.
 * The branch target and boolean-result copies still differ.
 * Check: python3 tools/check_func.py --version us func_L41_0061C668 nonmatching/shared/func_L41_0061C668.c --diff
 */
#include "common.h"
extern u32 D_002204A0;
extern u32 D_002204A8;
extern s32 D_00223754;
s32 func_005112C8(s32);
s32 func_L41_0061D570(s32 *);

static inline s32 func_L41_0061C668_inl(s32 arg0) {
    u8 *p = (u8 *)func_005112C8(arg0);
    u64 r = 0;
    if (p != 0) {
        r = func_L41_0061D570((s32 *)p) != 0;
    }
    return r;
}

/* Tests whether the looked-up object is of kind 6 and owned, else asks func_L41_0061D570. */
s32 func_L41_0061C668(s32 arg0) {
    u8 *p;

    p = (u8 *)func_005112C8(arg0);
    if (p != 0 && ((*(u32 *)p & D_002204A8) >> D_002204A0) == 6 && p[0x2C] != 0) {
        return *(s32 *)(p + 4) == D_00223754;
    }
    return func_L41_0061C668_inl(arg0);
}
