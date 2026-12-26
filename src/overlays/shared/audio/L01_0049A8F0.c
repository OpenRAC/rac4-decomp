#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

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
extern s32 D_00222CF0;
extern s32 D_00222D00;
extern Hero *local_hero_get(s32);
extern void deferred_callback_slots_add(void *, void *, s32, void *, void *);
extern void announcer_clear(void);
extern void moby_set_state(void *, s32, s32);

/* Sets up the object once: takes both players' current values and registers its callback for two pairs of globals. */
s32 func_L01_0049A8F0(Announcer *arg0) {
    AnnouncerVars *v;

    if (arg0->state != 0) {
        return 0;
    }
    v = arg0->vars;
    v->unk20 = 0x8AC;
    announcer_moby = arg0;
    v->unk4 = -1;
    v->last_health_p1 = local_hero_get(0)->health;
    v->last_health_p2 = local_hero_get(1)->health;
    deferred_callback_slots_add(&mission_fade_callback_count, &mission_fade_callbacks, 4, announcer_clear, arg0);
    deferred_callback_slots_add(&D_00222CF0, &D_00222D00, 4, announcer_clear, arg0);
    moby_set_state(arg0, 1, -1);
    return 1;
}
