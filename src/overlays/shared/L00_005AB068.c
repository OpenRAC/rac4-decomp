#include "common.h"

typedef struct Ent {
    s32 x0;
    u8 pad4[0xC];
    s32 x10;
    s32 x14;
    u8 pad18[0x34];
} Ent;

typedef struct Hdr {
    u8 pad0[0x22];
    s16 x22;
} Hdr;

extern Hdr D_0023A740;
extern Ent D_0023AAD8[];
extern s32 D_001D3F40[];
s32 D_0021E3D0 = 0;

extern s32 func_L00_005AB248(s32);
extern void func_004576A0(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00455E78(void *, s32, s32, s32, s64, f32, f32);
extern void func_00449E98(s32, s32, s32, s32, u64);

void func_L00_005AB068(void) {
    u8 buf[0x20];
    s32 r;
    s32 top;
    s32 h;
    s32 i;

    r = func_L00_005AB248(D_0023AAD8[D_0023A740.x22].x0);
    if (r == 0) {
        return;
    }
    func_004576A0(buf, 0, D_0023AAD8[D_0023A740.x22].x14, 0, D_001D3F40[0], D_001D3F40[0] / 2,
                  D_0023AAD8[D_0023A740.x22].x10, 0x12, 1);
    func_00455E78(buf, D_0021E3D0, r, -1, 0x80000000LL, 1.0f, 1.0f);
    top = D_0023AAD8[D_0023A740.x22].x14 - 2;
    h = D_0023AAD8[D_0023A740.x22].x14 - 4;
    for (i = 0; i < 20; i++) {
        func_00449E98(top - h, top, -D_001D3F40[0], D_001D3F40[0] * 2, 0x0F000000);
        h = h * 0x12 / 0x14;
    }
    func_004576A0(buf, 0, D_0023AAD8[D_0023A740.x22].x14, 0, D_001D3F40[0], D_001D3F40[0] / 2,
                  D_0023AAD8[D_0023A740.x22].x10, 0x12, 1);
    func_00455E78(buf, D_0021E3D0, r, -1, 0x80000000LL, 1.0f, 1.0f);
}
