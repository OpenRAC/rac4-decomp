#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern u8 anim_track_float4_vtable[];

extern void func_004EE6E8(u8 *, s32);

/* Destructor: installs this class's method table, then runs the base destructor. */
void anim_track_float4_destructor(void *self, s32 flags)
{
    *(void **)((u8 *)self + 4) = anim_track_float4_vtable;
    func_004EE6E8(self, flags);
}
