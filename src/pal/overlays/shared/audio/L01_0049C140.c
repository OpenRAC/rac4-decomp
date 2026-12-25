#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct V_0049A7E8 {
    s32 pad0;
    s32 unk4;
    u8 pad8[0x18 - 0x8];
    f32 unk18;
    f32 unk1C;
    s32 unk20;
} V_0049A7E8;

typedef struct M_0049A7E8 {
    u8 pad0[0x20];
    u8 unk20;
    u8 pad21[0xAC - 0x21];
    V_0049A7E8 *unkAC;
} M_0049A7E8;

typedef struct G_0049A7E8 {
    u8 pad0[0x2E20];
    f32 unk2E20;
} G_0049A7E8;

M_0049A7E8 *announcer_moby = 0;
extern s32 D_00222DD0;
extern s32 D_00222DE0;
extern s32 D_00222DF0;
extern s32 D_00222E00;
extern G_0049A7E8 *func_00511CC0(s32);
extern void func_L01_00589620(void *, void *, s32, void *, void *);
extern void announcer_clear(void);
extern void func_00474368(void *, s32, s32);

s32 func_L01_0049C140(M_0049A7E8 *arg0) {
    V_0049A7E8 *v;

    if (arg0->unk20 != 0) {
        return 0;
    }
    v = arg0->unkAC;
    v->unk20 = 0x73A;
    announcer_moby = arg0;
    v->unk4 = -1;
    v->unk18 = func_00511CC0(0)->unk2E20;
    v->unk1C = func_00511CC0(1)->unk2E20;
    func_L01_00589620(&D_00222DD0, &D_00222DE0, 4, announcer_clear, arg0);
    func_L01_00589620(&D_00222DF0, &D_00222E00, 4, announcer_clear, arg0);
    func_00474368(arg0, 1, -1);
    return 1;
}
