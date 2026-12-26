#include "common.h"
#include "names/game.h"
typedef struct Object Object;
typedef struct {
    char pad[0x38];
    u64 *first;
    u64 *second;
    char pad40[0x1C];
    Object *held;
} Data;
extern Data *moby_get_motion_vars(Object *);
extern void moby_motion_classify_anim_set(Object *, u64 *);
static inline s32 initialized(u64 *p)
{
    return *p != 0;
}
/* Stores a moby's two animation set tables in its motion data and classifies the animations into
   each table that is still empty, using the carried moby for the second. */
void moby_motion_set_anim_sets(Object *moby, u64 *own_sets, u64 *held_sets)
{
    Data *motion = moby_get_motion_vars(moby);
    if (motion) {
        motion->second = held_sets;
        motion->first = own_sets;
        if (own_sets && !initialized(own_sets))
            moby_motion_classify_anim_set(moby, own_sets);
        if (motion->held && motion->second && !initialized(motion->second))
            moby_motion_classify_anim_set(motion->held, motion->second);
    }
}
