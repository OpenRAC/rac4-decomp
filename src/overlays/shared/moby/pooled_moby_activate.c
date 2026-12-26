#include "common.h"
#include "names/game.h"
#include "names/levels.h"
typedef long long s128;

void moby_set_state(void *object, s32 state, s32 animation);

s32 spawn_wave_has_free_pool_slot(s32);

/* Brings a parked object back when the check on the second argument passes and it is in state 1
   or 4: moves it to its saved position, stores the two arguments, shows it and puts it in state
   3. Returns 1 when it did. */
s32 pooled_moby_activate(void *moby, s32 arg1, s32 arg2) {
    u8 state;
    void *pvars;
    void *class_data;
    s32 collision;

    if ((spawn_wave_has_free_pool_slot(arg2) != 0) && ((state = (*(u8 *)((s8 *)(moby) + (0x20))), (state == 1)) || (state == 4))) {
        pvars = (*(void **)((s8 *)(moby) + (0xAC)));
        (*(s128 *)((s8 *)(moby) + (0x10))) = (s128) (*(s128 *)((s8 *)(pvars) + (0)));
        (*(s32 *)((s8 *)(pvars) + (0x10))) = arg1;
        (*(s32 *)((s8 *)(pvars) + (0x14))) = arg2;
        (*(s8 *)((s8 *)(moby) + (0x31))) = 1;
        (*(u16 *)((s8 *)(moby) + (0x34))) = (u16) ((*(u16 *)((s8 *)(moby) + (0x34))) & 0xFFFE);
        class_data = (*(void **)((s8 *)(moby) + (0x24)));
        collision = (*(s32 *)((s8 *)(class_data) + (0x10)));
        (*(s8 *)((s8 *)(moby) + (0x23))) = 0;
        (*(s32 *)((s8 *)(moby) + (0x98))) = collision;
        moby_set_state(moby, 3, -1);
        return 1;
    }
    return 0;
}
