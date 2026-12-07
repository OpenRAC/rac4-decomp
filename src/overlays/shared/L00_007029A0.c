#include "common.h"

extern void *func_006AA550(void *, void *, void *);
extern void *func_L00_006A99B0(void *);
extern s32 D_0021DB4C;
extern s32 D_002204A0;
extern s32 D_002204A8;
extern s32 D_002204B0;

// Remove references to inactive objects and update a child state.
void func_L00_007029A0(u8 *p) {
    u8 *h;
    u8 *o;
    u8 *obj;
    u8 *r;
    s32 key;
    struct { u8 b; } active;

    h = *(u8 **)(p + 0x1848);
    if (h == 0 || h[0x20] == 0xFE || h[0x20] == 0xFD) {
        *(u8 **)(p + 0x1848) = 0;
    }
    h = *(u8 **)(p + 0x2DEC);
    if (h == 0 || h[0x20] == 0xFE || h[0x20] == 0xFD) {
        *(u8 **)(p + 0x2DEC) = 0;
    }
    h = *(u8 **)(p + 0x5F0);
    if (h == 0 || h[0x20] == 0xFE || h[0x20] == 0xFD) {
        *(u8 **)(p + 0x5F0) = 0;
    }
    o = func_L00_006A99B0(*(void **)(p + 0x1848));
    active.b = 0;
    if (o != 0) {
        if (*(s32 *)(o + 0x25CC) != 0x9B) {
            r = *(u8 **)(o + 0x2F28);
            if (r != 0) {
                active.b = *(s32 *)(r + 4) != 0;
            }
        }
    }
    if (active.b != 0) {
        *(s32 *)(*(u8 **)(*(u8 **)(p + 0x2F28) + 4) + 0x50) =
            *(s32 *)(*(u8 **)(*(u8 **)(o + 0x2F28) + 4) + 0x38) ^ D_0021DB4C;
    } else {
        obj = ((void *(*)(void *))func_006AA550)(*(void **)(p + 0x1848));
        if (obj != 0 &&
            ((u32)(*(s32 *)obj & D_002204A8) >> D_002204A0) == 6 &&
            ((u8 *(*)(void *))*(void **)(*(u8 **)(obj + 0x14) + 0x10))(obj) != 0 &&
            *(s16 *)(((u8 *(*)(void *))*(void **)(*(u8 **)(obj + 0x14) + 0x10))(obj) + 0xBC) == 0x253A) {
            *(s32 *)(*(u8 **)(*(u8 **)(p + 0x2F28) + 4) + 0x50) = *(s32 *)obj ^ D_0021DB4C;
        } else {
            key = D_0021DB4C;
            *(s32 *)(*(u8 **)(*(u8 **)(p + 0x2F28) + 4) + 0x50) = D_002204B0 ^ key;
        }
    }
}
