#include "common.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

extern void func_L00_006F5760(void *);
extern void moby_set_state(void *, s32, s32);

void *meteor_shower_moby = 0;

/* Initializes the countdown object: remembers it, hides it, sets the frames left from the
   seconds in pvars and switches it to state 1. */
void meteor_shower_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    meteor_shower_moby = moby;
    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 1;
    *(s32 *)(vars + 0x70) = (s32)(*(s16 *)(vars + 0x74) * 60.0f);
    func_L00_006F5760(moby);
    moby_set_state(moby, 1, -1);
}
