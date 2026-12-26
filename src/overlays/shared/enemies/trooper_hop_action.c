#include "common.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct O { char _p[0x68]; u8 next_state; } O;
extern void moby_launch_forward(void *, f32, f32);
extern void moby_jump_sync_anim(void *, f32, f32, f32);
extern void moby_set_state(void *, u8, s32);
/* Action handler: sets two motion values at the start, updates each frame, and at the end sets
   the state held in the moby byte at 0x68. */
s32 trooper_hop_action(O *moby, s32 event) {
    switch (event) {
 case 0: moby_launch_forward(moby, 0.06666667f, 0.13333334f); break;
 case 1: moby_jump_sync_anim(moby, 10.0f, 20.0f, 32.0f); break;
 case 4: moby_set_state(moby, moby->next_state, -1); break;
 }
 return 1;
}
