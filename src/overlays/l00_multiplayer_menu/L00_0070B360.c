#include "common.h"

extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_00719A28(void *, u8 *, s32, s32, s32, s32, s32, f32);
extern u8 *D_00220D14;
extern u8 D_00220A78[];

/* Multiplayer menu: if requested, check owner entity and build a request. */
s32 func_L00_0070B360(s32 arg0) {
    s32 ret;
    u8 *owner;
    u8 *o;
    u8 *e;

    ret = 1;
    owner = D_00220D14;
    if (arg0 == 2) {
        o = *(u8 **)(owner + 0x108);
        e = NULL;
        if (o != NULL) {
            e = (*(u8 *)(o + 0xA8) ^ 1) ? NULL : o;
        }
        if (e == NULL) {
            func_L00_00719A28(owner, D_00220A78, func_L00_005C9F50(0x1732), 4, 0, 0, 0, 0.6f);
            ret = 2;
        }
    }
    return ret;
}
