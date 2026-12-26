#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void timed_vanish_start(void);
extern f32 angle_add(f32, f32);
extern void timed_vanish_place_parts(u8 *);
extern s32 linked_mobys_all_done(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void shot_explosion_spawn(u8 *);
extern void moby_delete(u8 *);

/* Turns the object slowly; once all its linked mobys report done it waits the first delay in
   seconds, hides itself, and deletes itself after the second delay. */
void timed_vanish_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);

    if (*(u8 *)(moby + 0x20) == 0) {
        timed_vanish_start();
    }
    *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.0043633235f);
    timed_vanish_place_parts(moby);

    switch (*(u8 *)(moby + 0x20)) {
    case 1:
        if (linked_mobys_all_done(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        *(u16 *)(moby + 0x6A) += 1;
        if (*(u16 *)(moby + 0x6A) >= (s32)((f32)*(s32 *)(vars + 0x80) * 60.0f)) {
            shot_explosion_spawn(moby);
            *(u8 *)(moby + 0x31) = 0;
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 1;
            moby_set_state(moby, 3, -1);
        }
        break;
    case 3:
        *(u16 *)(moby + 0x6A) += 1;
        if (*(u16 *)(moby + 0x6A) >= (s32)((f32)*(s32 *)(vars + 0x84) * 60.0f)) {
            moby_delete(moby);
        }
        break;
    }
}
