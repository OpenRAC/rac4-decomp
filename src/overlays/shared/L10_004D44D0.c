#include "common.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern s32 func_L01_0056CDB0(u8 *object);
extern void spawn_link_clear(void *);
extern void moby_pool_release(void *);
extern void moby_set_state_level(void *, s32, s32);
extern void moby_unit_disable(void *);

/* Initialize the linked state and choose the next handler. */
void func_L10_004D44D0(void *object, s32 skipCleanup) {
    u8 *state = *(u8 **)((u8 *)object + 0xAC);
    func_L01_0056CDB0(object);
    spawn_link_clear(object);
    moby_unit_disable(object);
    *(s32 *)(state + 0x444) = 0;
    moby_set_state_level(object, 1, 0);
    if (state[0x3F8] == 0) {
        moby_pool_release(object);
    } else if (skipCleanup == 0) {
        func_L00_005DD4A0(object);
    }
}
