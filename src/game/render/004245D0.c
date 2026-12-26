#include "common.h"
#include "names/game_data.h"

typedef struct EffectMoby EffectMoby;
struct EffectMoby {
    char _p0[0xAC];
    s32 pvars;
};

s32 func_00452958(void *, s32, void *);
extern s32 effect_ribbon_style_view[];
extern s32 D_221288_[];
#define D_003CFC88 (D_003CFC88_[0])
#define D_221288 (D_221288_[0])

/* Draws the effect with its style (pvars +0x80) and texture. */
void func_004245D0(EffectMoby *moby) {
    func_00452958(&D_221288, moby->pvars + 0x80, &effect_ribbon_style);
}
