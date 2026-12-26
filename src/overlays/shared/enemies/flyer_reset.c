/* cflags: -mvu0-use-vf0-vf2 -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern void moby_set_anim_frame(u8 *,s32,f32);
extern void moby_unit_enable(u8 *);
extern f32 rand_range(f32,f32);
extern void moby_set_state(u8 *,u8,s32);

/* Resets the creature: records its position as home, clears motion values, lifts it one unit,
   picks a random delay and goes to state 1. */
void flyer_reset(u8 *moby)
{
    u8 *pvars=*(u8 **)(moby+0xac);
    *(vu0_q *)(pvars+0x4e0)=*(vu0_q *)(moby+0x10);
    moby_set_anim_frame(moby,0,0.0f);
    moby_unit_enable(moby);
    *(s32 *)(pvars+0x334)=0;
    *(s32 *)(pvars+0x33c)=3;
    // Start the local actor one unit above its recorded position.
    *(vu0_q *)(moby+0x10)=vu0_add_z(*(vu0_q *)(moby+0x10),vu0_scalar(0x3f800000));
    *(f32 *)(pvars+0x4d0)=rand_range(1.0f,3.0f);
    moby_set_state(moby,1,-1);
}
