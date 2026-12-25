#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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
extern s32 D_00222CD0;
extern s32 D_00222CE0;
extern s32 D_00222CF0;
extern s32 D_00222D00;
extern G_0049A7E8 *local_hero_get(s32);
extern void func_L01_00585360(void *, void *, s32, void *, void *);
extern void announcer_clear(void);
extern void moby_set_state(void *, s32, s32);

/* Sets up the object once: takes both players' current values and registers its callback for two pairs of globals. */
s32 func_L01_0049A8F0(M_0049A7E8 *arg0) {
    V_0049A7E8 *v;

    if (arg0->unk20 != 0) {
        return 0;
    }
    v = arg0->unkAC;
    v->unk20 = 0x8AC;
    announcer_moby = arg0;
    v->unk4 = -1;
    v->unk18 = local_hero_get(0)->unk2E20;
    v->unk1C = local_hero_get(1)->unk2E20;
    func_L01_00585360(&D_00222CD0, &D_00222CE0, 4, announcer_clear, arg0);
    func_L01_00585360(&D_00222CF0, &D_00222D00, 4, announcer_clear, arg0);
    moby_set_state(arg0, 1, -1);
    return 1;
}
