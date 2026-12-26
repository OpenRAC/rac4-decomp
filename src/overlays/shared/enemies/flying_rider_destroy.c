#include "common.h"
#include "names/levels.h"

extern void func_L00_0066CCE8(void *, s32);
extern s32 encounter_refund_reinforcement(u8 *object);
extern void spawn_link_clear(void *arg0);
extern s32 moby_pool_release(void *object);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_unit_disable(u8 *obj);

/* Tears the object down: runs four cleanup calls, hides the linked moby at vars+0x450 and enters
   state 7. */
void flying_rider_destroy(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *link;
    u8 *link_again;

    encounter_refund_reinforcement(moby);
    spawn_link_clear(moby);
    moby_unit_disable(moby);
    moby_pool_release(moby);
    link = *(u8 **)(vars + 0x450);
    if (link != 0) {
        *(u16 *)(link + 0x34) = *(u16 *)(link + 0x34) | 0x41;
        link_again = *(u8 **)(vars + 0x450);
        *(u16 *)(link_again + 0x34) = *(u16 *)(link_again + 0x34) & 0xEFFF;
        *(s32 *)(*(u8 **)(vars + 0x450) + 0x98) = 0;
        func_L00_0066CCE8(*(u8 **)(vars + 0x450), 1);
    }
    moby_set_state_level(moby, 7, 5);
}
