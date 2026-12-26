#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 turret_get_attack_type(void *);
extern s32 turret_attack_condition_met(void *, s32);
extern f32 func_L00_005E6118(f32, f32);
extern f32 turret_attack_weights[];

/* Picks an attack index from 0 to 5: the one preferred by the attack type if it is allowed,
   otherwise a random choice among the allowed ones, weighted by the table. */
s32 turret_choose_attack(void *moby)
{
    s32 attack;
    s32 i;
    u32 allowed_mask;
    f32 total_weight;
    f32 pick;

    attack = -1;
    switch (turret_get_attack_type(moby)) {
    case 5:
        attack = 2;
        break;
    case 4:
        attack = 1;
        break;
    case 6:
        attack = 3;
        break;
    }
    if (attack != -1 && turret_attack_condition_met(moby, attack) != 0) {
        return attack;
    }
    total_weight = 0.0f;
    allowed_mask = 0;
    attack = 0;
    do {
        if (turret_attack_condition_met(moby, attack) != 0) {
            total_weight += turret_attack_weights[attack * 4 + 2];
            allowed_mask |= 1 << attack;
        }
        attack++;
    } while (attack < 6);
    pick = func_L00_005E6118(0.0f, total_weight);
    i = 0;
    do {
        if (allowed_mask & (1 << i)) {
            pick -= turret_attack_weights[i * 4 + 2];
            if (pick <= 0.0f) {
                return i;
            }
        }
        i++;
    } while (i < 6);
    return 0;
}
