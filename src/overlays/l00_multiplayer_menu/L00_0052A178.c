/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern u8 D_004A1AF8[];

// Packs the 5 words of arg1's state into 0x21 bytes at arg0 and clears arg1's count
void func_L00_0052A178(u8 *arg0, u8 *arg1) {
    u8 *s1;
    u8 *a1;
    u64 a3;
    s32 v0;
    s32 a2;
    s32 a0;

    s1 = arg1 + 0x38;
    a1 = D_004A1AF8;
    v0 = *(s32 *)(arg1 + 0xB8);
    a2 = v0 >> 2;
    a0 = v0 & 3;
    a3 = ((u64 *)s1)[a2];
    switch (a0) {
    case 0:
        a3 = (u64)D_004A1AF8[0] << 24;
        a1 = D_004A1AF8 + 1;
    case 1:
        a3 |= (u64)*a1 << 16;
        a1 += 1;
    case 2:
        a3 |= (u64)*a1 << 8;
        a1 += 1;
    case 3:
        a3 |= *a1;
    }
    ((u64 *)s1)[a2] = a3;
    a2 += 1;
    if (*(s32 *)(arg1 + 0xB8) >= 0x38) {
        if (a2 < 0x10) {
            do {
                *(u64 *)(s1 + a2 * 8) = 0;
                a2 += 1;
            } while (a2 < 0x10);
        }
        (*(void (**)(u8 *, u8 *, s32))(arg1 + 0xBC))(arg1, s1, 0x40);
        a2 = 0;
    }
    if (a2 < 0xE) {
        do {
            *(u64 *)(s1 + a2 * 8) = 0;
            a2 += 1;
        } while (a2 < 0xE);
    }
    *(u64 *)(s1 + 0x70) = *(u64 *)(arg1 + 0x30);
    *(u64 *)(s1 + 0x78) = *(u64 *)(arg1 + 0x28);
    (*(void (**)(u8 *, u8 *, s32))(arg1 + 0xBC))(arg1, s1, 0x40);

    a3 = *(u64 *)(arg1 + 0x0);
    a1 = arg0;
    *a1 = (u8)((a3 >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(a3 & 0xFF);
    a1 += 1;
    a3 = *(u64 *)(arg1 + 0x8);
    *a1 = (u8)((a3 >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(a3 & 0xFF);
    a1 += 1;
    a3 = *(u64 *)(arg1 + 0x10);
    *a1 = (u8)((a3 >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(a3 & 0xFF);
    a1 += 1;
    a3 = *(u64 *)(arg1 + 0x18);
    *a1 = (u8)((a3 >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(a3 & 0xFF);
    a1 += 1;
    a3 = *(u64 *)(arg1 + 0x20);
    *a1 = (u8)((a3 >> 24) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 16) & 0xFF);
    a1 += 1;
    *a1 = (u8)((a3 >> 8) & 0xFF);
    a1 += 1;
    *a1 = (u8)(a3 & 0xFF);
    *(s32 *)(arg1 + 0xB8) = 0;
}
