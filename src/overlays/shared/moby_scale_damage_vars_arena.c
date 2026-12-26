#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    f32 value;
    s32 count;
} Counter;

extern void *moby_get_damage_vars(void *object);
extern s32 is_multiplayer;
extern s32 is_offline_arena_level;
extern f32 arena_damage_vars_scale;

/* Rescale the count and update its floating-point copy. */
void moby_scale_damage_vars_arena(void *object)
{
    if (is_multiplayer == 0 && is_offline_arena_level == 1) {
        Counter *obj = moby_get_damage_vars(object);

        if (obj != NULL) {
            s16 count = (s32)(obj->count * arena_damage_vars_scale);
            obj->count = count;
            obj->value = count;
        }
    }
}
