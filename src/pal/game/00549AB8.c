#include "common.h"
#include "names/pal/game.h"

extern void *weapon_def_get_pal(void *, s32);

f32 func_00549AB8(void *object)
{
    void *data = weapon_def_get_pal(object, 0);
    return *(f32 *)((u8 *)data + 0x48) * 0.0200000014f;
}
