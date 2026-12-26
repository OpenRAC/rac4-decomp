/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

void spawn_link_clear(void *);
void func_00591BD8(u8 *, s32, s32);
void moby_unit_disable(s32);

/* Calls `spawn_link_clear` and `moby_unit_disable` on the moby, then sets state 9. */
void pop_up_turret_deactivate(s32 moby) {
    spawn_link_clear((void *)moby);
    moby_unit_disable(moby);
    func_00591BD8((u8 *)moby, 9, -1);
}
