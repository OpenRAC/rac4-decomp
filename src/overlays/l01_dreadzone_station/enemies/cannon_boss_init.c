#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L00_005F9BC0(void *obj);
extern void func_L00_005FA008(void *obj, void *tab, s32 z);
extern void func_L00_005FE398(void *obj, f32 a, f32 b, f32 c, f32 d);
extern void func_L00_005FE408(void *obj, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g);
extern void func_L00_005FE4A8(void *obj, f32 a, f32 b, f32 c);
extern void func_L01_004E35D0(void *arg0);
extern void func_L01_00569EA0(void *arg0);
extern void moby_scale_damage_vars_by_difficulty(void *obj, s32 v);
extern void moby_reaction_vars_setup();
extern s32 cannon_boss_hero_defeat_count_short;
extern s32 cannon_boss_anim_sets[];

// Initialise an object's state block: flags, tuning floats, counters, then run the follow-up setup calls.
void cannon_boss_init(u8 *moby) {
    u8 *vars;
    u8 *s0;
    u8 *v1;
    u8 *t5;
    s32 p;
    s32 m1;
    u8 *f3F0;
    s32 v;

    vars = *(u8 **)(moby + 0xAC);
    moby[0x30] = 0xFF;
    *(u16 *)(moby + 0x32) = 0xFF;
    s0 = vars + 0x50;
    func_L00_005F9BC0(moby);
    moby_reaction_vars_setup(moby, -1, -1, 5, -1, 0xFFFF, 0xFFFF, -1, -1);
    func_L00_005FE398(moby, 1.0f, 1.0f, 2.0f, 6.0f);
    func_L00_005FE408(moby, 0.00555555569f, 0.00555555569f, 0.0833333358f, 0.166666672f, 0.0666666701f, 0.0666666701f, 0.183333337f);
    func_L00_005FE4A8(moby, 0.00397547241f, 0.00397547241f, 0.238528341f);
    *(f32 *)(s0 + 0x10) = 0.5f;
    *(f32 *)(s0 + 0x14) = 0.5f;
    *(s32 *)(vars + 0x50) |= 0x103;
    func_L00_005FA008(moby, cannon_boss_anim_sets, 0);
    v1 = vars + 0x310;
    *(f32 *)(v1 + 0x44) = 2.25f;
    *(s16 *)(v1 + 0x1C) = 3;
    *(s16 *)(v1 + 0x1A) = 1;
    *(s32 *)(v1 + 0x30) = *(s32 *)(vars + 0x490);
    t5 = vars + 0x280;
    v = *(s32 *)(t5 + 0x78);
    v &= -0x101;
    *(s16 *)(t5 + 0x2C) = 8;
    v &= -0x401;
    t5[0x30] = 0x14;
    v &= -0x21;
    t5[0x32] = 0xE;
    v &= 0xFF7FFFFF;
    *(f32 *)(t5 + 0x14) = 4.0f;
    v &= 0xFFFF7FFF;
    t5[0x36] = 0;
    v &= 0xFDFFFFFF;
    t5[0x3C] = 1;
    *(s32 *)(t5 + 0x78) = v;
    t5[0x44] = 1;
    *(s32 *)(s0 + 0x48) = -1;
    if (*(s32 *)(t5 + 4) < 2) {
        *(s32 *)(t5 + 4) = 200;
        *(f32 *)(vars + 0x280) = (f32)*(s32 *)(vars + 0x284);
    }
    f3F0 = vars + 0x3F0;
    m1 = (s32)(vars + 0x438);
    {
        u8 fill = 10;
        p = (s32)(vars + 0x288);
        do {
            if (*(u8 *)p < 2)
                *(u8 *)p = fill;
            p++;
        } while (p < (s32)(vars + 0x28C));
    }
    moby_scale_damage_vars_by_difficulty(moby, cannon_boss_hero_defeat_count_short);
    *(f32 *)(f3F0 + 4) = 1.0f;
    *(s32 *)(f3F0 + 8) |= 4;
    *(u16 *)(moby + 0x36) |= 0x10;
    *(s32 *)(vars + 0x54C) = 0;
    *(s32 *)(vars + 0x544) = 0xA8C;
    func_L01_00569EA0((void *)m1);
    func_L01_004E35D0(moby);
}
