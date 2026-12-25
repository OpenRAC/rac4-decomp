/* cflags: -mno-split-addresses */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void *func_L00_005BD3C0(s16);
extern void func_L00_0066AA58(void *, void *, s32);
extern s32 func_L00_0066CC08(void *, s32);
extern void func_L00_0066CD78(s32);
extern void func_L01_004D6DD8(void *);
extern void func_L01_00599C28(void *, u128, void *, void *);
extern u128 D_222B50[];

/* Keeps the vehicle's height and related angles in its private data, and starts a sound while
   its vertical offset or the next value is non-zero, stopping it otherwise. */
void func_L01_004D7008(void *moby) {
    u8 *moby_bytes = (u8 *)moby;
    u8 *pvars = *(u8 **)(moby_bytes + 0xAC);
    u128 position = *(u128 *)(moby_bytes + 0xF0);
    f32 height = *(f32 *)(pvars + 0x2B0);
    f32 d;

    *(f32 *)(pvars + 0x240) = ((f32 *)&position)[2] - height;
    *(f32 *)(moby_bytes + 0xF8) = height;
    d = *(f32 *)(pvars + 0x2D0);
    *(f32 *)(pvars + 0x250) = d;
    *(f32 *)(pvars + 0x1A8) = d;
    *(f32 *)(pvars + 0x228) = d;

    if (moby_bytes[0x20] != 2) {
        func_L01_004D6DD8(moby);
    }

    if (fabsf(*(f32 *)(pvars + 0x240)) > 0.0f || fabsf(*(f32 *)(pvars + 0x244)) > 0.0f) {
        if (*(s32 *)(pvars + 0x264) == -1 || !func_L00_0066CC08(moby, *(s16 *)(pvars + 0x264))) {
            *(s32 *)(pvars + 0x264) = -1;
            func_L00_0066AA58(pvars + 0x264, moby, 4);
        }
    } else {
        u8 *sound = func_L00_005BD3C0(*(s16 *)(pvars + 0x264));
        if (sound != 0 && moby == *(void **)(sound + 0x1C) && sound[0x10] != 0) {
            func_L00_0066CD78(*(s32 *)(pvars + 0x264));
            *(s32 *)(pvars + 0x264) = -1;
        }
    }

    func_L01_00599C28(pvars + 0x50, D_222B50[0], &position, moby_bytes + 0xF0);
}
