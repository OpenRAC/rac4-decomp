#include "common.h"
#include "names/pal/game.h"

extern void *weapon_def_get_pal(void *, s32);

/* Returns the speed of a weapon's shots per frame, the value at +0x48 of its definition divided by 50. */
f32 weapon_get_shot_speed(void *object)
{
    void *data = weapon_def_get_pal(object, 0);
    return *(f32 *)((u8 *)data + 0x48) * 0.0200000014f;
}
