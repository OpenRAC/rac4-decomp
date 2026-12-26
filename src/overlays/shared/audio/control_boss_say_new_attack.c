#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 rand_pick_no_repeat(s32 *arg0, s32 arg1, ...);
extern s32 game_frame_count;
extern s16 message_queue_count[];

/* Has the boss say one of four lines, at most every 1800 frames and not within 900 of another
   line. */
void control_boss_say_new_attack(u8 *moby) {
    u8 *vars;
    s32 now;
    s32 line;

    vars = *(u8 **)(moby + 0xAC);
    now = game_frame_count;
    if ((now - 0x708) >= *(s32 *)(vars + 0x230)) {
        if ((now - 0x384) >= *(s32 *)(vars + 0x21C)) {
            if (message_queue_count[0] == 0) {
                line = rand_pick_no_repeat((s32 *)(vars + 0x234), 4, 0x2B15, 0x2B3D, 0x2B31, 0x2B33);
                *(s32 *)(vars + 0x218) = line;
                if (line >= 0) {
                    *(s32 *)(vars + 0x230) = game_frame_count;
                    *(s32 *)(vars + 0x21C) = game_frame_count;
                    func_L00_005C9638(*(s16 *)(vars + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
                }
            }
        }
    }
}
