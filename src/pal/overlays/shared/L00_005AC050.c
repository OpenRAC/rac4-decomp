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

extern Hdr D_0023A840;
extern Ent D_0023ABD8[];
extern s32 D_001D3FC0[];
s32 D_0021E450 = 0;

extern s32 func_L00_005AC230(s32);
extern void func_00457EB8(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00456690(void *, s32, s32, s32, s64, f32, f32);
extern void func_0044A540(s32, s32, s32, s32, u64);

void func_L00_005AC050(void) {
    u8 buf[0x20];
    s32 r;
    s32 top;
    s32 h;
    s32 i;

    r = func_L00_005AC230(D_0023ABD8[D_0023A840.x22].x0);
    if (r == 0) {
        return;
    }
    func_00457EB8(buf, 0, D_0023ABD8[D_0023A840.x22].x14, 0, D_001D3FC0[0], D_001D3FC0[0] / 2,
                  D_0023ABD8[D_0023A840.x22].x10, 0x12, 1);
    func_00456690(buf, D_0021E450, r, -1, 0x80000000LL, 1.0f, 1.0f);
    top = D_0023ABD8[D_0023A840.x22].x14 - 2;
    h = D_0023ABD8[D_0023A840.x22].x14 - 4;
    for (i = 0; i < 20; i++) {
        func_0044A540(top - h, top, -D_001D3FC0[0], D_001D3FC0[0] * 2, 0x0F000000);
        h = h * 0x12 / 0x14;
    }
    func_00457EB8(buf, 0, D_0023ABD8[D_0023A840.x22].x14, 0, D_001D3FC0[0], D_001D3FC0[0] / 2,
                  D_0023ABD8[D_0023A840.x22].x10, 0x12, 1);
    func_00456690(buf, D_0021E450, r, -1, 0x80000000LL, 1.0f, 1.0f);
}
