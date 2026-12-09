#include "common.h"

#include "vu0.h"

extern f32 func_L00_005E7830(f32);
extern vu0_q func_L00_005EC538(vu0_q, vu0_q, s32, f32);
extern void func_L01_00470528(void *, void *);

/* Advances the 0x54 value, stores a 128-bit result at 0x30 and sets the flags at 0x50 and 0x4C. */
void func_L01_00470450(void *arg0) {
    void *temp_s3;
    vu0_q a;
    vu0_q b;
    vu0_q res;

    temp_s3 = *(void **)((u8 *)arg0 + 0xAC);
    a = *(vu0_q *)((u8 *)temp_s3 + 0x10);
    b = *(vu0_q *)((u8 *)temp_s3 + 0x20);
    res = func_L00_005EC538(a, b, 0, func_L00_005E7830(*(f32 *)((u8 *)temp_s3 + 0x54)));
    *(vu0_q *)((u8 *)temp_s3 + 0x30) = res;
    *(f32 *)((u8 *)temp_s3 + 0x54) = *(f32 *)((u8 *)temp_s3 + 0x54) + *(f32 *)((u8 *)temp_s3 + 0x58);
    func_L01_00470528(arg0, (u8 *)temp_s3 + 0x30);
    if (*(f32 *)((u8 *)temp_s3 + 0x54) > 0.9f) {
        *(s32 *)((u8 *)temp_s3 + 0x50) = 1;
    } else {
        *(s32 *)((u8 *)temp_s3 + 0x50) = 0;
    }
    if (*(f32 *)((u8 *)temp_s3 + 0x54) >= 1.0f) {
        *(f32 *)((u8 *)temp_s3 + 0x54) = 1.0f;
        *(s16 *)((u8 *)temp_s3 + 0x4C) = 1;
    }
}
