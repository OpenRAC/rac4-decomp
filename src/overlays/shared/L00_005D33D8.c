#include "common.h"

extern s32 D_00269DA0[];
extern u8 D_004C8F48[];
extern void func_L00_005BCCA8(s32, void *, s32);
s32 D_0021E968 = 0;

/* Repack arg0's entries into arg1's slot list and mark the table slots they use. */
void func_L00_005D33D8(s32 *arg0, s32 *arg1, s32 *arg2) {
    s32 count;
    s32 extra;
    s32 *cur;
    s32 *src;
    s32 base;
    s32 i;
    s32 val;
    u16 *p;
    s16 *dst;
    s32 w;
    s32 end;
    s32 e;

    cur = arg0 + 4;
    extra = arg0[1];
    base = arg1[0];
    count = arg0[0];
    src = cur + count;
    arg1[0] = (base + extra + 0x3F) & 0xFFFFFFC0;
    if (extra != 0) {
        func_L00_005BCCA8(base, src, extra);
    }
    for (i = 0; i < count; i++, cur++) {
        if (cur[0] >= 0 && D_004C8F48[i] == 0) {
            val = base + cur[0];
            D_00269DA0[i] = val;
            if (D_0021E968 < i + 1) {
                D_0021E968 = i + 1;
            }
            p = (u16 *)val;
            dst = (s16 *)val;
            for (;;) {
                e = *(s16 *)p;
                w = ((s16 *)*arg2)[*p & 0x7FFF];
                end = e & 0x8000;
                if (w >= 0) {
                    *dst++ = w;
                }
                if (end) {
                    if (D_00269DA0[i] < (s32)dst) {
                        dst[-1] |= 0x8000;
                    } else {
                        D_00269DA0[i] = 0;
                    }
                    goto next;
                }
                p++;
            }
        next:;
        }
    }
}
