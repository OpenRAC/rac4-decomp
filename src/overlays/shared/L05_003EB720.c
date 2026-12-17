#include "pal/effect_0041B550.h"
#include "pal/l05_00363038.h"
extern s32 func_0041B500(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                  f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                  PalEffectQuad);

typedef struct Trail {
    PalEffectQuad x0;
    u8 _p10[0x10];
    PalEffectQuad x20;
    f32 x30;
    f32 x34;
    f32 x38;
    s16 x3C;
    s16 x3E;
    s16 x40;
    s16 x42;
    u8 _p44[0x4];
    s16 x48;
    s16 x4A;
    f32 x4C;
    f32 x50;
    u8 _p54[0xC];
    u32 x60;
    u32 x64;
    u32 x68;
    u8 _p6C[0x4];
    s16 x70;
    u8 _p72[0x2];
    f32 x74;
    u8 _p78[0x8];
} Trail;

extern s32 D_L05_003B7CD8[];
extern u8 D_L05_00244740[];
extern s32 D_L05_00222950[2];
extern Trail D_L05_003A2080;

extern void func_004EE000(s32 owner_id);
extern s32 func_L00_005A7230(PalEffectQuad *, s32, u8 *, PalEffectQuad *, f32);
extern void func_004EE150(void);
extern void func_L00_005E8F58(s32, PalEffectQuad, u8 *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern PalEffectQuad func_0047ACC0(PalEffectQuad, s32);
extern s32 func_004E1F90(s32, s32, void *);
extern u32 func_00453C68(u32, u32, f32);
extern f32 func_004725D8(f32, f32);
extern void func_004329D8(Trail *, s32);

// Calls func_004EE000 with the +0x2F14 id of entry vars->x20 of D_00363038 (-1 if none), func_L00_005E8F58, then func_0041B500 with fixed colours (vars->x38 == -1) or shades of D_L05_003B7CD8[vars->x38], then func_004329D8 on a filled copy of D_L05_003A2080.
void func_L05_003EB720(u8 *moby) {
    u8 *vars;
    PalEffectQuad *pos;
    s32 id;
    s32 r;
    PalEffectQuad dir;
    u32 c0;
    u32 c2;
    u32 c4;
    u32 c6;
    u32 c8;
    u32 c;
    Trail trail;

    vars = *(u8 **)(moby + 0xAC);
    pos = (PalEffectQuad *)(vars + 0x10);
    id = *(s32 *)(vars + 0x20);
    if (id >= 0 && D_00363038[id] != NULL) {
        id = *(s32 *)(D_00363038[id] + 0x2F14);
    } else {
        id = -1;
    }
    func_004EE000(id);
    r = func_L00_005A7230(pos, 0x1000, moby, NULL, 4.0f);
    func_004EE150();
    func_L00_005E8F58((s32)moby, *(PalEffectQuad *)(vars + 0x10), D_L05_00244740, r, *(s32 *)(moby + 0xB8),
                      *(s32 *)(vars + 0x28), 3, 2, *(s32 *)(vars + 0x24), *(f32 *)(vars + 0x2C), 2.0f, 2.0f);
    dir = func_0047ACC0(*(PalEffectQuad *)(vars + 0x10), 1);
    func_004E1F90(0, 0, moby);
    if (*(s32 *)(vars + 0x38) == -1) {
        func_0041B500(*(PalEffectQuad *)(vars + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.55f, 0.0f, 0.0f,
                      0.0f, 0, 1, 0, 0, 0, 0, 0, 0, 0x7F1010, 0x600000, 0xFF4040, 0xFF0000, 0xFF0000, 0xFF3030,
                      0x7FFF6060, 0x28FF0000, 0xFF3030, 0, 0, 0, *(PalEffectQuad *)D_L05_00222950);
    } else {
        c0 = D_L05_003B7CD8[*(s32 *)(vars + 0x38)];
        c2 = func_00453C68(c0, 0x808080, 0.2f);
        c4 = func_00453C68(D_L05_003B7CD8[*(s32 *)(vars + 0x38)], 0x808080, 0.4f);
        c6 = func_00453C68(D_L05_003B7CD8[*(s32 *)(vars + 0x38)], 0x808080, 0.6f);
        c8 = func_00453C68(D_L05_003B7CD8[*(s32 *)(vars + 0x38)], 0x808080, 0.8f);
        func_0041B500(*(PalEffectQuad *)(vars + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x23, 0, 0.55f, 0.0f, 0.0f,
                      0.0f, 0, 0, 0, 0, 0, 0, 0, 0, c4, c2, c8, c0, c6, c6, c6 | 0x7F000000, 0, 0, 0, 0, 0,
                      *(PalEffectQuad *)D_L05_00222950);
    }
    trail = D_L05_003A2080;
    trail.x38 = func_004725D8(0.4f, 1.0f);
    trail.x34 = 1.0f;
    trail.x74 = 1.4f;
    trail.x20 = dir;
    trail.x30 = 10.0f;
    trail.x42 = 0x23;
    trail.x40 = 0x2D;
    trail.x70 = 2;
    trail.x4C = 0.45f;
    trail.x48 = 0x28;
    trail.x3E = 0xA;
    trail.x4A = 0xF;
    trail.x3C = 0xF;
    trail.x50 = 2.0f;
    if (*(s32 *)(vars + 0x38) == -1) {
        trail.x60 = 0x807F1010;
        trail.x64 = 0x80FF4040;
        trail.x68 = 0x80FF3030;
    } else {
        c = func_00453C68(D_L05_003B7CD8[*(s32 *)(vars + 0x38)], 0x808080, 0.3f) | 0x7F000000;
        trail.x60 = c;
        trail.x68 = c;
        trail.x64 = c;
    }
    trail.x0 = *(PalEffectQuad *)(vars + 0x10);
    func_004329D8(&trail, 5);
}
