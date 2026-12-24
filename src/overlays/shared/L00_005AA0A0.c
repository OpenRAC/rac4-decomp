/* cflags: @divpad -ffast-math */
#include "common.h"

extern void func_00448C68(s32);
extern void func_004E7E58(s32, s32, s32, s32);
extern void func_L00_005AB068(void);
extern void func_L00_005AADD0(s32, f32);
extern void func_L00_005AA528(s32, f32);
extern void func_00449BF8(s32, s32, s32, s32);
extern void func_00448D98(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s32 f0[2];
    u8 pad8[0x14];
    u16 f1C;
    u8 pad1E[4];
    s16 f22;
    u8 pad24[2];
    s16 f26;
    u8 pad28[4];
    s32 f2C;
    s32 f30;
    s32 f34;
    u8 pad38[0x340];
    s32 f378;
    s32 f37C;
} S_23A740;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x28];
    s32 f48;
} S_23AAD8;

extern S_23A740 D_0023A740;
extern S_23AAD8 D_0023AAD8[];
extern s32 D_001DFCF4[];
extern f32 D_00222190;

s32 D_0021E3D8 __attribute__((weak)) = 0;

void func_L00_005AA0A0(void) {
    s32 i;
    f32 fade;

    if (D_0023A740.f26 != 0) {
        func_00448C68(0);
        func_004E7E58(D_0023A740.f0[(s16)(D_0023A740.f1C ^ 1)] + 0x10, D_001DFCF4[0], 0x200, 0x1A0);
        func_L00_005AB068();

        switch (D_0023AAD8[D_0023A740.f22].f18) {
            case 0:
                for (i = 0; i < D_0023AAD8[D_0023A740.f22].f1C; i++) {
                    f32 t;
                    s32 cur = D_0023A740.f2C;
                    s32 fadeLen = D_0021E3D8;
                    if (cur < fadeLen) {
                        t = (f32)cur / (f32)fadeLen;
                    } else {
                        s32 dur = D_0023AAD8[D_0023A740.f22].f48;
                        if (dur - fadeLen < cur) {
                            t = (f32)(dur - cur) / (f32)fadeLen;
                        } else {
                            t = 1.0f;
                        }
                    }
                    func_L00_005AADD0(i, t);
                }
                break;

            case 1:
            case 2:
                {
                    s32 j = 0;
                    while (j < D_0023AAD8[D_0023A740.f22].f1C) {
                        s32 next = j + 1;
                        f32 t = 1.0f - ((f32)D_0023A740.f2C - (f32)(D_0023AAD8[D_0023A740.f22].f1C - next) * (f32)D_0023A740.f378) / (f32)D_0023A740.f37C;
                        func_L00_005AA528(j, t);
                        j = next;
                    }
                }
                break;
        }

        fade = 0.0f;
        if (D_0023A740.f30 == 0) {
            fade = 1.0f;
        } else if (D_0023A740.f34 % 3 == 2 && D_0023A740.f2C < D_0021E3D8) {
            fade = 1.0f - (f32)(D_0023A740.f2C - 1) / (f32)D_0021E3D8;
            fade = MIN(fade, 1.0f);
            fade = MAX(fade, 0.0f);
        } else if (D_0023A740.f34 % 3 == 0 && D_0023A740.f30 - D_0021E3D8 < D_0023A740.f2C) {
            fade = 1.0f - (f32)((D_0023A740.f30 - D_0023A740.f2C) - 1) / (f32)D_0021E3D8;
            fade = MIN(fade, 1.0f);
            fade = MAX(fade, 0.0f);
        }

        func_00449BF8(0, 0, 0, (s32)(fade * 255.0f));
        func_00448D98();
    } else {
        func_00449BF8(0, 0, 0, (s32)(D_00222190 * 128.0f));
    }
}
