/* cflags: */
/* C from the PAL source src/pal/game/0044AE78.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern s32 D_001D3F40[];
extern s32 D_00221E20;
extern s32 D_00221270;
extern s32 func_0044DF08(s32, u32, s64);

s32 func_0044A7D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u64 arg4, u64 arg5, u64 arg6, s32 arg7, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17) {
    s32 x1;
    s32 x0;
    s32 y0;
    s32 y1;
    s32 u0;
    s32 u1;
    s32 v0;
    s32 v1;
    s32 du;
    s32 dv;
    s32 end0;
    s32 end1;
    s32 buffer;
    u64 first;
    u64 head;
    u64 st0;
    u64 st1;
    u64 q28;
    u64 q38;
    f32 scale = 16.0f;

    f14 = (f12 + f14) * scale;
    f15 = (f13 + f15) * scale;
    f12 *= scale;
    f13 *= scale;
    f16 *= scale;
    f17 *= scale;
    du = (s32)f16;
    dv = (s32)f17;
    x1 = (s32)f12 + D_001D3F40[4] - 8;
    x0 = (s32)f14 + D_001D3F40[4] - 8;
    y0 = (s32)f13 + D_001D3F40[5] - 8;
    y1 = (s32)f15 + D_001D3F40[5] - 8;
    u1 = x1 + du;
    v0 = y0 + dv;
    u0 = x0 + du;
    v1 = y1 + dv;
    if (x1 > 0x9000 || x0 < 0x7000 || y0 > 0x9000 || y1 < 0x7000) {
        return 0;
    }
    if (arg7 != 0) {
        x1 = (x1 & 0xFFF0) + 8;
        x0 = (x0 & 0xFFF0) + 8;
        y0 = (y0 & 0xFFF0) + 8;
        y1 = (y1 & 0xFFF0) + 8;
        u1 = (u1 & 0xFFF0) + 8;
        u0 = (u0 & 0xFFF0) + 8;
        v0 = (v0 & 0xFFF0) + 8;
        v1 = (v1 & 0xFFF0) + 8;
    }
    end0 = arg0 + arg2;
    end1 = arg1 + arg3;
    first = ((u64)(end0 - 1) << 14) | 0xA;
    head = ((u64)arg0 << 4) | first | ((u64)arg1 << 24) | ((u64)(end1 - 1) << 34);
    st0 = (arg1 << 20) | (arg0 << 4);
    st1 = (end1 << 20) | (end0 << 4);
    q28 = (u64)u1 | ((u64)v0 << 16);
    q38 = (u64)u0 | ((u64)v1 << 16);
    buffer = D_00221E20;
    *(u64 *)(buffer + 0x00) = arg6;
    *(u64 *)(buffer + 0x08) = 0x156;
    *(u64 *)(buffer + 0x10) = head;
    *(u64 *)(buffer + 0x18) = arg5;
    *(u64 *)(buffer + 0x20) = st0;
    *(u64 *)(buffer + 0x38) = q38;
    *(u64 *)(buffer + 0x30) = st1;
    *(u64 *)(buffer + 0x28) = q28;
    *(u64 *)(buffer + 0x40) = arg6;
    *(u64 *)(buffer + 0x48) = 0x156;
    *(u64 *)(buffer + 0x50) = head;
    *(u64 *)(buffer + 0x58) = arg4;
    *(u64 *)(buffer + 0x60) = st0;
    *(u64 *)(buffer + 0x68) = (u64)x1 | ((u64)y0 << 16);
    *(u64 *)(buffer + 0x70) = st1;
    *(u64 *)(buffer + 0x78) = (u64)x0 | ((u64)y1 << 16);
    D_00221E20 += 0x80;
    func_0044DF08((s32)&D_00221270, 6, arg6);
    return 1;
}
