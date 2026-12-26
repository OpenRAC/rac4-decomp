#include "common.h"
#include "names/levels.h"

extern void func_00488BD0();
extern void func_L00_005DD4A0(void *);
extern void func_L00_0066CCE8(void *, s32);
extern s32 encounter_refund_reinforcement(u8 *object);
extern void spawn_link_clear(void *arg0);
extern s32 moby_pool_release(void *object);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_unit_disable(u8 *obj);
extern void flyer_links_clear();

/* tears down an object's child list and switches state */
void flyer_leader_teardown(u8 *arg0, s32 arg1) {
    u8 *state = *(u8 **)(arg0 + 0xAC);
    u8 *n;
    u8 *next;
    flyer_links_clear(arg0);
    func_L00_0066CCE8(arg0, 0);
    n = *(u8 **)(state + 0x244);
    if (n != 0) {
        do {
            next = *(u8 **)(*(u8 **)(n + 0xAC) + 0x2A4);
            func_00488BD0(n);
            n = next;
        } while (n != 0);
    }
    *(s32 *)(state + 0x244) = 0;
    encounter_refund_reinforcement(arg0);
    spawn_link_clear(arg0);
    moby_unit_disable(arg0);
    moby_pool_release(arg0);
    moby_set_state_level(arg0, 7, 2);
    if (*(u8 *)(state + 0x1A8) == 0) {
        moby_pool_release(arg0);
    } else if (arg1 == 0) {
        func_L00_005DD4A0(arg0);
    }
}
