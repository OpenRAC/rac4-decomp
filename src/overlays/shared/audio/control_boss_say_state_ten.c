#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_frame_count;
extern struct {
    u8 pad[0xC];
    s16 unkC;
} D_00247880;
extern s32 rand_pick_no_repeat(u8 *, s32, s32, s32, s32);
extern void message_request(s32, s32, s32, s32, f32, f32, f32, f32);

/* Has the boss say one of three lines, at most every 1800 frames and not within 900 of another
   line. */
void control_boss_say_state_ten(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 now = game_frame_count;
    s32 line;

    if (now - 0x708 < *(s32 *)(vars + 0x238)) {
        return;
    }
    if (now - 0x384 < *(s32 *)(vars + 0x21C)) {
        return;
    }
    if (D_00247880.unkC != 0) {
        return;
    }

    line = rand_pick_no_repeat(vars + 0x23C, 3, 0x2B17, 0x2B18, 0x2B19);
    *(s32 *)(vars + 0x218) = line;
    if (line >= 0) {
        *(s32 *)(vars + 0x238) = game_frame_count;
        *(s32 *)(vars + 0x21C) = game_frame_count;
        message_request(*(s16 *)(vars + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
    }
}
