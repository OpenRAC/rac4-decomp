/* cflags: @divpad */
#include "common.h"
#include "names/game.h"

extern void *local_hero_get(s32 arg0);
extern s32 weapon_is_withheld(void *unused, s32 kind);
extern s32 weapon_add_experience(u8 *a0, s32 a1, s32 a2);

typedef struct {
    s32 unk0;
    f32 weapon_weights[20];
} KillCredit;

/* Splits total over 20 slots by weight / sum of weights, via `weapon_add_experience`, skipping slots `weapon_is_withheld` flags. */
void kill_credit_award_experience(KillCredit *record, s32 experience)
{
    f32 sum;
    f32 inverse_sum;
    u8 *hero;
    s32 i;
    s32 j;

    sum = 0.0f;
    for (j = 0; j < 20; j++) {
        sum += record->weapon_weights[j];
    }
    inverse_sum = 1.0f / sum;
    hero = local_hero_get(0);
    for (i = 0; i < 20; i++) {
        s32 amount = (f32)experience * record->weapon_weights[i] * inverse_sum;
        if (!weapon_is_withheld(hero, i)) {
            weapon_add_experience(*(u8 **)(hero + 0x26E4), i, amount);
        }
    }
}
