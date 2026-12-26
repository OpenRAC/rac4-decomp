#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 gs_state_cache[];
extern s32 gs_state_cache_update(s32, s32, s32);
extern void gs_add_register_write(s32, s32, s32);

/* Queues a GS register write. With the state cache active it is skipped when the value has not
   changed, unless force is set. */
void gs_set_register_cached(s32 context, s32 register_number, s32 value, s32 force)
{
    if (gs_state_cache[0] == 0)
        gs_add_register_write(register_number, value, 0);
    else if (gs_state_cache_update(context, register_number, value) || force)
        gs_add_register_write(register_number, value, 1);
}
