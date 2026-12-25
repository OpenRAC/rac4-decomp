/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

extern void *local_hero_get(s32 arg0);
extern s32 func_00527340(void *unused, s32 kind);
extern s32 weapon_add_experience(u8 *a0, s32 a1, s32 a2);

typedef struct {
    s32 unk0;
    f32 weights[20];
} Type1;

/* Splits total over 20 slots by weight / sum of weights, via `weapon_add_experience`, skipping slots func_00527340 flags. */
void kill_credit_award_experience(Type1 *record, s32 experience)
{
    f32 sum;
    f32 inverse_sum;
    u8 *hero;
    s32 i;
    s32 j;

    sum = 0.0f;
    for (j = 0; j < 20; j++) {
        sum += record->weights[j];
    }
    inverse_sum = 1.0f / sum;
    hero = local_hero_get(0);
    for (i = 0; i < 20; i++) {
        s32 amount = (f32)experience * record->weights[i] * inverse_sum;
        if (!func_00527340(hero, i)) {
            weapon_add_experience(*(u8 **)(hero + 0x26E4), i, amount);
        }
    }
}
