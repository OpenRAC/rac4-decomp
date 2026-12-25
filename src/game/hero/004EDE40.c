#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

/* Returns 1 or the halfword at +0xBC of arg0's +0x2EC record, storing that record into D_0022084C; returns 0 when D_002208D4 < `game_frame_count`. */
extern void *local_hero_get(s32 arg0);
extern s32 game_frame_count;
extern s32 D_0022084C;
s32 D_002208D4 = 0;

/* Returns the class of the hero's held item moby (the first hero by default), or 1 when there is
   none, and remembers the moby. Returns 0 while the frame counter is below D_002208D4. */
s16 func_004EDE40(void *hero) {
    void *held_moby;

    if (hero == NULL) {
        hero = local_hero_get(0);
    }
    if (D_002208D4 >= game_frame_count) {
        held_moby = *(void **)((u8 *)hero + 0x2EC);
        D_0022084C = (s32) held_moby;
        if (held_moby != NULL) {
            return *(s16 *)((u8 *)held_moby + 0xBC);
        }
        return 1;
    }
    D_0022084C = 0;
    return 0;
}
