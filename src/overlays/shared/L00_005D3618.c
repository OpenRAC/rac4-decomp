#include "common.h"

extern s32 D_00222514;
extern s32 D_00222518;
extern s32 D_00275440[];

/* Copies block, patches position, then fills relocation table */
void func_L00_005D3618(s32 *p, s32 *position) {
    s32 size;
    u8 *src;
    s32 i;
    s32 *q;
    D_00222514 = p[0];
    size = p[2];
    src = (u8 *)p + p[1];
    D_00222518 = *position;
    *position = (*position + size + 0x3F) & 0xFFFFFFC0;
    p += 4;
    if (size != 0) {
        func_L00_005BCCA8(D_00222518, src, size);
    }
    for (i = 0; i < D_00222514; i++) {
        q = (s32 *)(D_00222518 + *p++);
        D_00275440[i] = (s32)q;
        q[1] = 0;
    }
}
