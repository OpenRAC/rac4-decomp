#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Defined in this file: retail reaches it through $gp outside a delay slot,
   which ps2eeas only does for data defined above (tools/ps2eeas_sdata.py). */
s32 camera_look_block_flags = 0;

/* Sets the look camera block flag of a view, which makes the next look camera takeover check of
   that view refuse once. */
void camera_block_look(s32 view) {
    s32 *flag = (s32 *)&camera_look_block_flags + view;
    *flag = 1;
}

/* Returns the look camera block flag of a view. */
s32 camera_get_look_block(s32 view)
{
    return *(s32 *)((u32)&camera_look_block_flags + ((u32)view << 2));
}
