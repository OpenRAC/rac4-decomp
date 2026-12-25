/* cflags: @divpad */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 value250;
    s32 value254;
    s32 value258;
} Global_L01_00405040;

extern Global_L01_00405040 view_fog;
extern u8 D_00222BCC;
extern u8 D_00222BCD;
extern u8 D_00222BCE;
extern f32 D_00222BD0;
extern f32 D_00222BD4;
extern f32 D_00222BD8;
extern f32 D_00222BDC;
extern s32 func_00453CE8(s32 *);
extern void func_004481E8(void);

void blast_fog_flash_update(u8 *object) {
    if (*(s32 *)(object + 0x4C) > 0) {
        f32 t;
        f32 r;
        f32 g;
        f32 b;
        f32 a228;
        f32 a22C;
        f32 a238;
        f32 a23C;
        func_00453CE8((s32 *)(object + 0x4C));
        t = (f32)*(s32 *)(object + 0x4C) / 25.0f;
        r = D_00222BCC;
        g = D_00222BCD;
        b = D_00222BCE;
        a228 = D_00222BD0;
        a22C = D_00222BD4;
        a238 = D_00222BD8;
        a23C = D_00222BDC;
        view_fog.value250 = r + (255.0f - r) * t;
        view_fog.value254 = g + (255.0f - g) * t;
        view_fog.value258 = b + (255.0f - b) * t;
        view_fog.f228 = a228 + (0.0f - a228) * t;
        a22C += (*(f32 *)(object + 0x48) * 1024.0f * 0.4f - a22C) * t;
        view_fog.f238 = a238 + (255.0f - a238) * t;
        view_fog.f23C = a23C + (100.0f - a23C) * t;
        view_fog.f22C = a22C;
        func_004481E8();
    }
}
