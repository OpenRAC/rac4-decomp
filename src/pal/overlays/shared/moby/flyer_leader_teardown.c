/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void flyer_follower_deactivate(u8 *);
extern void flyer_links_clear(u8 *);
extern void encounter_refund_reinforcement(u8 *);
extern void spawn_link_clear_pal(u8 *);
extern void moby_delete_pal(void *);
extern void moby_pool_release_pal(u8 *);
extern void func_00474368(u8 *, unsigned char, int);
extern void moby_unit_disable_pal(u8 *);
extern void sound_stop_moby_voices(u8 *, int);

/* Remove the linked members and finish the object. */
void flyer_leader_teardown(u8 *moby, int arg1)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *member;
    u8 *next;

    flyer_links_clear(moby);
    sound_stop_moby_voices(moby, 0);
    member = *(u8 **)(vars + 0x244);
    while (member) {
        next = *(u8 **)(*(u8 **)(member + 0xAC) + 0x2A4);
        flyer_follower_deactivate(member);
        member = next;
    }
    *(u8 **)(vars + 0x244) = 0;
    encounter_refund_reinforcement(moby);
    spawn_link_clear_pal(moby);
    moby_unit_disable_pal(moby);
    moby_pool_release_pal(moby);
    func_00474368(moby, 7, 2);
    if (!vars[0x1A8]) {
        moby_pool_release_pal(moby);
    } else if (!arg1) {
        moby_delete_pal(moby);
    }
}
