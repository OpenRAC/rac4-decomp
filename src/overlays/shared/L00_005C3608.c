#include "common.h"

extern s32 func_L00_005F13D8(void);
extern void *func_L00_006A99B0(void *);
extern s32 func_L00_006F5030(void *, s32);
extern s32 D_0021E6B4;

/* Decide whether object arg1 qualifies for the action on arg0; returns 1 when it does. */
s32 func_L00_005C3608(u8 *arg0, u8 *arg1) {
    u8 *s0;
    u8 *s2;
    u8 *s1;
    void *a;
    void *vt;
    s32 v1;
    s32 r;

    s0 = arg1;
    s2 = arg0;
    v1 = *(s16 *)(s0 + 0xBC);
    if (v1 == 0x210D) {
        return 1;
    }
    if (s0[0x31] == 0) {
        return 0;
    }
    if (v1 == 0x19C0 || v1 == 0x1AE6 || v1 == 0x244B || v1 == 0x209A) {
        return 0;
    }
    if ((s32)s0 == *(s32 *)(s2 + 0xBC)) {
        return 0;
    }
    if ((*(u16 *)(s0 + 0x34) & 0x1000) == 0) {
        return 0;
    }
    if (*(void **)(s0 + 0x24) == 0) {
        return 0;
    }
    s1 = *(u8 **)(s2 + 0x130);
    a = func_L00_006A99B0(s0);
    if (a != 0 && D_0021E6B4 == 1) {
        vt = *(void **)((u8 *)a + 0x14);
        r = ((s32 (*)(void *, s32))(*(void **)((u8 *)vt + 0x1C)))(a, *(s32 *)(s1 + 0x2F14));
        if (r != 0) {
            return 0;
        }
    }
    r = ((s32 (*)(void *))func_L00_005F13D8)(s0);
    if ((*(u8 **)(s0 + 0x24))[0x46] == 5 || r == 0x40 ||
        ((*(u8 **)(s0 + 0x24))[0x46] == 0x11 &&
         (*(s16 *)(s0 + 0xBC) == 0x2077 || *(s16 *)(s0 + 0xBC) == 0x253A) &&
         s1 != 0 && *(s32 *)(s1 + 0x2318) == 0xD)) {
        return 1;
    }
    if ((*(u8 **)(s0 + 0x24))[0x46] == 0xD) {
        if (func_L00_006F5030(s0, *(s32 *)(*(u8 **)(s2 + 0x130) + 0x2F14)) != 0) {
            return 1;
        }
    }
    return 0;
}
