#include "common.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern s32 encounter_refund_reinforcement(u8 *object);
extern void spawn_link_clear(void *);
extern void moby_pool_release(void *);
extern void moby_set_state_level(void *, s32, s32);
extern void moby_unit_disable(void *);

/* Initialize the linked state and choose the next handler. */
void path_ship_reset_l10(void *object, s32 skipCleanup) {
    u8 *state = *(u8 **)((u8 *)object + 0xAC);
    encounter_refund_reinforcement(object);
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
