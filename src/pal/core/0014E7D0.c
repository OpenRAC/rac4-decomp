/* cflags: -fno-opt-stack @divpad */
#include "common.h"

typedef struct Type2 {
    u8 pad0[0x20];
    s16 f20;
    u8 pad22[2];
    f32 f24;
    s16 f28;
    u8 pad2A[2];
    f32 f2C;
} Type2;

typedef struct Type1 {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x24];
    f32 f30;
    f32 f34;
    u8 pad38[0xC];
    s32 f44;
    Type2 *f48;
} Type1;

typedef struct Type3 {
    u8 pad0[8];
    f32 f8[2];
    f32 f10;
    f32 f14;
} Type3;

extern s32 D_0016F7D0[];

extern void func_0014AC78__pal(f32 *arg0, f32 *arg1, f32 *spec, f32 *levels, f32 *places, s32 *count, s32 capacity);
extern void func_0014A8C8__pal(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3, f32 *arg4, s32 arg5, f32 arg6);
extern void func_0014C810__pal(s32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4, f32 *arg5, s32 arg6, s32 arg7);
extern void func_0014E5A0__pal(f32 *arg0, s32 n, f32 step);
extern void func_001481C0(void *destination, const void *source, u32 bytes);
extern void func_0014B008(f32 *arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern void func_0014B218(s32 arg0, f32 *arg1, f32 *arg2);
extern void func_0014A5E8(void *ring, s32 position, s32 length, void *destination);
extern void func_00147D50(f32 *src, s32 n, f32 k, f32 *dst);
extern void func_0014A1D8(f32 *values, s32 count);
extern f32 func_0014B5D8(f32 *arg0, s32 arg1, f32 *arg2, f32 arg3, f32 arg4);
extern f32 func_0014CCA0(f32 level, f32 value, f32 minimum, f32 speed, f32 target);

/* Estimate pitch and spectral envelope, then update the level from buffered samples. */
void func_0014E7D0__pal(void *arg0, f32 *arg1, f32 *arg2, Type3 *arg3, Type1 *arg4, s32 arg5, s32 arg6, s32 *arg7, f32 *arg8)
{
    f32 xbuf[100];
    f32 ybuf[100];
    f32 specbuf[256];
    f32 *x;
    f32 *y;
    f32 *spec;
    f32 out[292];
    f32 tmp[256];
    s32 len;
    s32 n;
    Type2 *s;
    f32 scale;
    f32 sum0;
    f32 sum1;
    f32 d;
    s32 i;
    s32 k;
    f32 *pitch;

    s32 reduced = D_0016F7D0[0] > 0;
    n = reduced ? 28 : 100;
    x = xbuf;
    y = ybuf;
    spec = specbuf;
    s = arg4->f48;
    func_0014AC78__pal(arg1, arg2, spec, x, y, &len, n);
    pitch = arg3->f8;
    scale = 512.0f / arg3->f8[0];
    func_0014A8C8__pal(spec, x, y, len, spec, n, scale);
    func_0014C810__pal(&arg4->f8, spec, pitch, &arg3->f8[1], x, y, len, n);
    func_0014E5A0__pal(spec, 0x100, scale);
    if (arg4->f44 != 0) {
        sum0 = 0.0f;
        sum1 = 0.0f;
        for (i = 0; i < 256; i++) {
            k = (s32)((f32)i * s->f24) + s->f20;
            if (i >= s->f28) {
                if ((u32)k < 256) {
                    tmp[i] = spec[k];
                } else if (k < 256) {
                    tmp[i] = spec[i];
                } else {
                    tmp[i] = spec[255];
                }
            } else {
                tmp[i] = spec[i];
            }
            sum0 += spec[i];
            sum1 += tmp[i];
        }
        d = (sum0 - sum1) * (1.0f / 256.0f);
        for (i = 0; i < 256; i++) {
            tmp[i] += d;
        }
        func_001481C0(spec, tmp, 0x100);
    }
    func_0014B008(spec, 0xC, &arg3->f10, x, y);
    if (arg4->f44 != 0) {
        s->f2C = 1.0f;
    }
    func_0014B218(0xC, y, &arg3->f14);
    func_0014A5E8(arg0, arg6 + 0x91, arg5, out);
    func_00147D50(out, arg5, 2.0f, out);
    func_0014A1D8(out, arg5);
    func_0014B5D8(out, arg5, arg8, pitch[0], 0.0f);
    pitch[1] = func_0014CCA0(*arg8, pitch[1], arg4->f30, pitch[0], arg4->f34);
}
