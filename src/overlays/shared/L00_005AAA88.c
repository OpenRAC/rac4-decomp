#include "common.h"

typedef struct Ent {
    s32 x0;
    u8 pad4[0xC];
    s32 x10;
    s32 x14;
    u8 pad18[0x8];
    s32 x20[11];
} Ent;

typedef struct Hdr {
    u8 pad0[0x22];
    s16 x22;
    u8 pad24[0x390 - 0x24];
    s32 x390;
} Hdr;

extern Hdr D_0023A740;
extern Ent D_0023AAD8[];
extern f32 D_0023AAC0[];
extern s32 D_001D3F40[];
s32 D_0021E3DC = 0;

extern s32 func_0011AB04(char *);
extern void func_00457220(char *, s32);
extern s32 func_L00_005AB550(f32, f32, f32);
extern f32 func_L00_005AAA18(f32);
extern f32 func_L00_005AAA60(f32);
extern void func_004576A0(void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00455E78(void *, s32, s32, s32, s64, f32, f32);
extern void func_00449E98(s32, s32, s32, s32, u64);

void func_L00_005AAA88(char *str, s32 mode, s32 color, s32 x, s32 kind, s32 flags, s32 k, f32 t) {
    u8 buf[0x20];
    s32 pos;
    s32 sel;
    f32 a;
    f32 sx;
    f32 sy;

    sel = flags & D_0021E3DC;
    pos = 0;
    func_00457220(str, func_0011AB04(str));
    sx = 1.0f;
    a = 0.0f;
    sy = sx;
    switch (mode) {
    case 1:
        pos = (s32)t;
    case 0:
        a = 1.0f;
        pos += D_001D3F40[0] / 2;
        break;
    case 2:
        if (sel == 0) {
            pos = func_L00_005AB550(D_0023AAC0[0], (f32)(D_001D3F40[0] / 2), t);
        } else {
            pos = D_001D3F40[0] - func_L00_005AB550(D_0023AAC0[0], (f32)(D_001D3F40[0] / 2), t);
        }
        a = t;
        goto scale;
    case 3:
        if (sel == 0) {
            pos = D_001D3F40[0] - func_L00_005AB550(D_0023AAC0[0], (f32)(D_001D3F40[0] / 2), 1.0f - t);
        } else {
            pos = func_L00_005AB550(D_0023AAC0[0], (f32)(D_001D3F40[0] / 2), 1.0f - t);
        }
        a = 1.0f - t;
    scale:
        sx = func_L00_005AAA18(a);
        sy = func_L00_005AAA60(a);
        break;
    }
    if (kind == 0) {
        s32 e = D_0023AAD8[D_0023A740.x22].x20[k];
        func_004576A0(buf, x, x + e, -D_001D3F40[0], D_001D3F40[0] * 2, pos, x + e / 2, D_0023A740.x390, 3);
        func_00455E78(buf, color, (s32)str, -1, 0x80000000LL, sy, sx);
    } else if (kind == 1) {
        func_00449E98(x + 2, x + D_0023AAD8[D_0023A740.x22].x20[k] - 2, -D_001D3F40[0], D_001D3F40[0] * 2,
                      (s32)(a * 96.0f) << 24);
    }
}
