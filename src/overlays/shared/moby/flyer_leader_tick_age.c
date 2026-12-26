#include "common.h"
#include "names/levels.h"

extern void flyer_links_update(u8 *object);

/* Advances the object's age counter and runs the follow-up update. */
void flyer_leader_tick_age(u8 *moby)
{
    *(u16 *)(moby + 0x6A) += 1;
    flyer_links_update(moby);
}
