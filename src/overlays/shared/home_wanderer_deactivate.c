#include "common.h"
#include "names/levels.h"



void func_00591BD8(u8 *, s32, s32);
void spawn_link_clear(void *);
void moby_unit_disable(s32);


/* Calls `spawn_link_clear` and `moby_unit_disable` on the moby, then sets state 3. */
void home_wanderer_deactivate(s32 moby) {
    spawn_link_clear((void *)moby);
    moby_unit_disable(moby);
    func_00591BD8((u8 *)moby, 3, -1);
}
