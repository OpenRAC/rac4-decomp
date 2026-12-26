#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct AnnouncerVars {
    s32 pad0;
    s32 unk4;
    u8 pad8[0x18 - 0x8];
    f32 last_health_p1;
    f32 last_health_p2;
    s32 unk20;
} AnnouncerVars;

typedef struct Announcer {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    AnnouncerVars *vars;
} Announcer;

typedef struct Hero {
    u8 pad0[0x2E20];
    f32 health;
} Hero;

Announcer *announcer_moby = 0;
extern s32 mission_fade_callback_count;
extern s32 mission_fade_callbacks;
extern s32 D_00222DF0;
extern s32 D_00222E00;
extern Hero *local_hero_get_pal(s32);
extern void deferred_callback_slots_add(void *, void *, s32, void *, void *);
extern void announcer_clear(void);
extern void func_00474368(void *, s32, s32);

s32 func_L01_0049C140(Announcer *arg0) {
    AnnouncerVars *v;

    if (arg0->state != 0) {
        return 0;
    }
    v = arg0->vars;
    v->unk20 = 0x73A;
    announcer_moby = arg0;
    v->unk4 = -1;
    v->last_health_p1 = local_hero_get_pal(0)->health;
    v->last_health_p2 = local_hero_get_pal(1)->health;
    deferred_callback_slots_add(&mission_fade_callback_count, &mission_fade_callbacks, 4, announcer_clear, arg0);
    deferred_callback_slots_add(&D_00222DF0, &D_00222E00, 4, announcer_clear, arg0);
    func_00474368(arg0, 1, -1);
    return 1;
}
