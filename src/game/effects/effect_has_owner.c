#include "common.h"
#include "names/game.h"

typedef struct EffectMoby EffectMoby;
typedef struct EffectVars EffectVars;
struct EffectVars {
    char _p0[0x70];
    s32 owner;
};
struct EffectMoby {
    char _p0[0xAC];
    EffectVars *vars;
};

/* Returns whether the effect has an owner. */
s32 effect_has_owner(EffectMoby *effect) {
    return effect->vars->owner != 0;
}
