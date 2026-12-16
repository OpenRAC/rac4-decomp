/* cflags: */
/* C from the PAL source src/pal/game/00447920.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    u8 pad0[0x460];
    s32 f460;
    u8 pad464[0xC];
} Type1;

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[0x8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 f250;
    s32 f254;
    s32 f258;
} Fog;

extern Type1 D_00229D80[];
extern Fog D_00237340;
extern u8 D_002207A4;
extern u8 D_002207A5;
extern u8 D_002207A6;
extern f32 D_002207A8;
extern f32 D_002207AC;
extern f32 D_002207B0;
extern f32 D_002207B4;
extern u8 D_0022132C;
extern u8 D_0022132D;
extern u8 D_0022132E;
extern f32 D_00221330;
extern f32 D_00221334;
extern f32 D_00221338;
extern f32 D_0022133C;
extern s32 D_002215F0;
extern s32 D_00221340;
extern void func_004481E8(void);

/* Loads the fog colour and ranges from one of two saved sets, picked by the camera's flag at +0x460. */
void func_004472E0(s32 idx)
{
    Type1 *c = &D_00229D80[idx];

    if (c->f460 != 0) {
        D_00237340.f250 = D_002207A4;
        D_00237340.f254 = D_002207A5;
        D_00237340.f258 = D_002207A6;
        D_00237340.f228 = D_002207A8;
        D_00237340.f22C = D_002207AC;
        D_00237340.f238 = D_002207B0;
        D_00237340.f23C = D_002207B4;
        D_002215F0 = 0x40000;
    } else {
        D_00237340.f250 = D_0022132C;
        D_00237340.f254 = D_0022132D;
        D_00237340.f258 = D_0022132E;
        D_00237340.f228 = D_00221330;
        D_00237340.f22C = D_00221334;
        D_00237340.f238 = D_00221338;
        D_00237340.f23C = D_0022133C;
        D_002215F0 = 0x7D0000;
    }
    func_004481E8();
    D_00221340 = 0;
}
