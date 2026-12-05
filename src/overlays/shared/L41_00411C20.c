#include "common.h"

extern s32 func_00411938(void *p);
extern s32 func_L41_00411448(void *p);
extern s32 func_L41_004114A8(u8 *p);
extern s32 func_L41_004114B8(u8 *p);
extern s32 func_L41_004114C8(u8 *p);
extern s32 D_0021E694;
extern u8 *D_0021DFF0;

// Decide whether the object takes its follow-up branch for arg1, returning 1 or 0.
s32 func_L41_00411C20(u8 *a0, u8 *a1) {
    s32 s2 = 0;
    long flag;
    s32 t;
    u8 *p;
    s32 r;

    if (func_00411938(a1) != 0) {
        goto done;
    }
    if (*(s32 *)(a0 + 0x25D4) == 0x14) {
        goto done;
    }
    flag = 0;
    p = *(u8 **)(a0 + 0x2EFC);
    if (p != NULL) {
        if (p[0x27B] != 0) {
            t = *(s32 *)(a0 + 0x25CC) == 0x31;
            flag = t;
        }
    }
    if ((flag & 0xFF) != 0) {
        goto done;
    }
    if (*(s32 *)(a0 + 0x25CC) == 0x31) {
        goto done;
    }
    if (!(*(f32 *)(a0 + 0x2E20) > 0.0f)) {
        goto done;
    }
    if (func_L41_00411448(a1) != 0) {
        s2 = 1;
        goto done;
    }
    if (func_L41_004114A8(a1) != 0) {
        s2 = 1;
        goto done;
    }
    if (func_L41_004114B8(a1) != 0) {
        r = 1;
        if (!(*(f32 *)(a0 + 0x2E20) < *(f32 *)(a0 + 0x2F24))) {
            r = 0;
        }
        s2 = r;
        if (D_0021E694 != 1) {
            goto done;
        }
        if (D_0021DFF0[0x32] == 0) {
            goto done;
        }
        if (*(s32 *)(a0 + 0x2F14) == 1) {
            s2 = 0;
        }
        goto done;
    }
    s2 = func_L41_004114C8(a1) != 0;
done:
    return s2;
}
