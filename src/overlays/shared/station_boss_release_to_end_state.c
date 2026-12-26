#include "common.h"
#include "names/levels.h"

extern void func_005D76A8(s32, s32, s32);
extern void func_L00_005DD4A0(s32);
extern s32 encounter_refund_reinforcement(void *);
extern void spawn_link_clear(void *);
extern void moby_pool_release(void *);
extern void moby_set_state_level(void *, s32, s32);
extern void moby_unit_disable(void *);

// Run the three update calls, release the linked +0x604 object, set +0x6A8 and
// move to state 0x1A (5), then run `moby_pool_release` when the +0x5D0 flag is
// clear.
void station_boss_release_to_end_state(void *object) {
    u8 *linked = *(u8 **)((u8 *)object + 0xAC);
    s32 value;
    encounter_refund_reinforcement(object);
    spawn_link_clear(object);
    moby_unit_disable(object);
    value = *(s32 *)(linked + 0x604);
    if (value != 0) {
        func_L00_005DD4A0(value);
        *(s32 *)(linked + 0x604) = 0;
    }
    func_005D76A8(0, 0x400, 0);
    *(s32 *)(linked + 0x6A8) = 1;
    moby_set_state_level(object, 0x1A, 5);
    if (*(u8 *)(linked + 0x5D0) == 0) moby_pool_release(object);
}
