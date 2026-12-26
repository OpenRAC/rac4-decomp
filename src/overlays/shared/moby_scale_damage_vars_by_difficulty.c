#include "common.h"
#include "pal/difficulty.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void *moby_get_damage_vars(void *object);

typedef struct {
    f32 f0;
    s32 f4;
} DamageVars;

/* Scales the two values of the object's data by a factor picked from the difficulty and arg1 thresholds. */
void moby_scale_damage_vars_by_difficulty(u8 *moby, s32 arg1)
{
    f32 scale = 1.0f;
    DamageVars *p;

    switch (game_difficulty) {
    case 0:
    case 1:
        if (arg1 >= 11) {
            scale = 0.5f;
        } else if (arg1 >= 10) {
            scale = 0.6f;
        } else if (arg1 >= 9) {
            scale = 0.7f;
        } else if (arg1 >= 8) {
            scale = 0.8f;
        } else if (arg1 >= 6) {
            scale = 0.9f;
        }
        break;
    case 2:
        if (arg1 >= 11) {
            scale = 0.6f;
        } else if (arg1 >= 10) {
            scale = 0.7f;
        } else if (arg1 >= 9) {
            scale = 0.7f;
        } else if (arg1 >= 8) {
            scale = 0.9f;
        } else if (arg1 >= 6) {
            scale = 0.9f;
        }
        break;
    case 3:
        if (arg1 >= 11) {
            scale = 0.7f;
        } else if (arg1 >= 10) {
            scale = 0.8f;
        } else if (arg1 >= 9) {
            scale = 0.9f;
        } else if (arg1 >= 8) {
            scale = 0.9f;
        } else if (arg1 >= 6) {
            scale = 0.9f;
        }
        break;
    }
    p = moby_get_damage_vars(moby);
    if (p != NULL) {
        p->f0 *= scale;
        p->f4 = (s32)((f32)p->f4 * scale);
    }
}
