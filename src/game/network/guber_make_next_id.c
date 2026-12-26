#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern u32 guber_free_lists[], guber_pools[];
extern s32 guber_strides[];
extern u32 guber_local_console_id;
extern u32 guber_make_id(s32, u32, s32);
/* Makes a new id for the next free object of a category, for the given player or the default
   one; returns -1 when none is free. */
u32 guber_make_next_id(s32 category, u32 player)
{
    u32 free_object = guber_free_lists[category];
    u32 owner = guber_local_console_id;
    if (player != ~0u)
        owner = player;
    if (free_object)
        return guber_make_id(category, owner, (s32)(free_object - guber_pools[category]) / guber_strides[category]);
    else
        return ~0u;
}
