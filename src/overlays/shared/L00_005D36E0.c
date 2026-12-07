#include "common.h"

extern s32 D_00222334;
extern s32 D_00222338;

typedef int u128 __attribute__((mode(TI)));

void func_L00_005D36E0(s32 *p, s32 *position) {
    s32 count;
    s32 size;
    s32 src_off;
    s32 base;
    u8 *src;
    s32 i;
    count = p[0];
    D_00222338 = count;
    src_off = p[1];
    size = p[2];
    src = (u8 *)p + src_off;
    D_00222334 = *position;
    *position = (*position + (count << 5) + 0x3F) & 0xFFFFFFC0;
    p += 4;
    for (i = 0; i < D_00222338; i++) {
        *(u128 *)((i << 5) + D_00222334) = *(u128 *)p;
        p += 4;
        *(s32 *)((i << 5) + D_00222334 + 0x14) = *p;
        *(s32 *)((i << 5) + D_00222334 + 0x18) = 0;
        p += 4;
    }
    base = *position;
    *position = (base + size + 0x3F) & 0xFFFFFFC0;
    if (size != 0) {
        func_L00_005BCCA8(base, src, size);
    }
    for (i = 0; i < D_00222338; i++) {
        *(s32 *)((i << 5) + D_00222334 + 0x10) = base + *p;
        p++;
    }
}
