#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 rand_pick_no_repeat(s32 *arg0, s32 arg1, ...);
extern s32 game_frame_count;
extern s16 message_queue_count[];

/* Has the level's boss say one of 17 general lines, unless too soon after its last lines or
   `message_queue_count` is set; a nonzero second argument skips those checks. */
void control_boss_say_general(u8 *moby, s32 force) {
    u8 *vars;
    s32 line;

    vars = *(u8 **)(moby + 0xAC);
    if (force != 0 || ((game_frame_count - 0xE10) >= *(s32 *)(vars + 0x220) && (game_frame_count - 0x384) >= *(s32 *)(vars + 0x21C) && message_queue_count[0] == 0)) {
        line = rand_pick_no_repeat((s32 *)(vars + 0x224), 0x11, 0x2B01, 0x2B07, 0x2B06, 0x2B23, 0x2B24, 0x2B25, 0x2B26, 0x2B2C, 0x2B2E, 0x2B30, 0x2B32, 0x2B37, 0x2B38, 0x2B3F, 0x2B40, 0x2B41, 0x2B04);
        *(s32 *)(vars + 0x218) = line;
        if (line >= 0) {
            *(s32 *)(vars + 0x220) = game_frame_count;
            *(s32 *)(vars + 0x21C) = game_frame_count;
            func_L00_005C9638(*(s16 *)(vars + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
