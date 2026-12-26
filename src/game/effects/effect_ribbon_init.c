#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[8];
    u8 active;
    u8 pad9[3];
    s32 value;
    u8 pad10[0x2B0];
} EffectRibbon;

typedef struct {
    u8 pad0[0x6C];
    f32 scale;
    u8 pad70[0xC];
    void *data;
    u8 style[8];
    s32 state;
    u8 pad8C[4];
    EffectRibbon *slots[3];
    u8 pad9C[0x88];
    s32 count;
    u8 pad128[0x18];
    EffectRibbon records[3];
} EffectRibbonVars;

typedef struct {
    u8 pad0[0xAC];
    EffectRibbonVars *state;
} EffectRibbonMoby;

extern u8 D_00221288;
extern u8 effect_ribbon_style[];
extern void ribbon_group_init(void *, void *, s32, u32, u32, u32, u32);
extern void ribbon_group_set_style(void *, void *, void *, s32);
extern void effect_ribbon_place_points(EffectRibbonMoby *, f32);

/* Sets up the pvars of an effect moby: radius 0.1, three empty records and its draw style. */
void effect_ribbon_init(EffectRibbonMoby *moby) {
    EffectRibbonVars *vars = moby->state;
    s32 i;

    vars->scale = 0.1f;
    vars->count = 3;
    for (i = 0; i < 3; i++) {
        vars->slots[i] = &vars->records[i];
        vars->slots[i]->active = 0;
        vars->slots[i]->value = 0;
    }
    ribbon_group_init(&D_00221288, vars->style, 11, 0x7F7F7F7F, 0x7F7F2000, 0x7F5F3F3F, 0x7F4F1000);
    vars->state = 0;
    vars->data = effect_ribbon_style;
    ribbon_group_set_style(&D_00221288, vars->style, vars->data, 1);
    effect_ribbon_place_points(moby, vars->scale);
}
