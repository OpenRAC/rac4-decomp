#include "common.h"
#include "names/levels.h"

extern void moby_look_at_update(u8 *object, u8 *state, s32 first_motion,
                              s32 second_motion, s32 enabled, s32 player);

/* Calls the look-at update, keeping the split setting already stored in the state. */
void moby_look_at_update_keep_split(u8 *moby, u8 *look, s32 first_joint, s32 second_joint, s32 hero_index)
{
    moby_look_at_update(moby, look, first_joint, second_joint,
                      *(s32 *)(look + 0x12C) != 0, hero_index);
}
