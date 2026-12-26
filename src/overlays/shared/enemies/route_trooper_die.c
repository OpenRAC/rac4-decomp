#include "common.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern void spawn_link_clear(void *arg0);
extern void moby_pool_release(void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_unit_disable(u8 *obj);

// Run the common updates and state change, then the follow-up for the linked object.
void route_trooper_die(void *object, s32 flag) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);

    spawn_link_clear(object);
    moby_unit_disable(object);
    moby_set_state_level(object, 0x1A, 9);
    if (linked[0x458] == 0) moby_pool_release(object);
    else if (flag == 0) func_L00_005DD4A0(object);
}
