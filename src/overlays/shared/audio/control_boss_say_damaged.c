#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Starts the request on the object at +0xAC when the two timers have run out and `message_queue_count` is clear, then stamps both timers. */
extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 rand_pick_no_repeat(s32 *arg0, s32 arg1, ...);
extern s16 message_queue_count[];
extern s32 game_frame_count;

/* Has the boss react to damage: one set of lines for a hit over 50, another when under 10%
   health remains, else a general set; at most every 5400 frames. */
void control_boss_say_damaged(u8 *moby, f32 damage)
{
    u8 *vars;
    s32 now;

    vars = *(u8 **)(moby + 0xAC);
    now = game_frame_count;
    if (now - 0x1518 >= *(s32 *)(vars + 0x240) && now - 0x384 >= *(s32 *)(vars + 0x21C) && message_queue_count[0] == 0) {
        if (damage > 50.0f) {
            *(s32 *)(vars + 0x218) = rand_pick_no_repeat((s32 *)(vars + 0x244), 3, 0x2B10, 0x2B11, 0x2B12);
        } else if (*(f32 *)(vars + 0x50) / (f32)*(s32 *)(vars + 0x54) < 0.1f) {
            *(s32 *)(vars + 0x218) = rand_pick_no_repeat((s32 *)(vars + 0x244), 2, 0x2B13, 0x2B14);
        } else {
            *(s32 *)(vars + 0x218) = rand_pick_no_repeat((s32 *)(vars + 0x244), 7, 0x2B1C, 0x2B1D, 0x2B1E, 0x2B1F, 0x2B20, 0x2B21, 0x2B1B);
        }
        if (*(s32 *)(vars + 0x218) >= 0) {
            *(s32 *)(vars + 0x240) = game_frame_count;
            *(s32 *)(vars + 0x21C) = game_frame_count;
            func_L00_005C9638((s16)*(s32 *)(vars + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
