#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 rand_pick_no_repeat(s32 *arg0, s32 arg1, ...);
extern s32 func_L00_005C9638(s16 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7);
extern s32 game_frame_count;

/* Has the boss say one of two lines, only while the time of this set is still zero or less, so
   usually once. */
void control_boss_say_players_down(void *moby) {
    void *vars;
    s32 line;

    vars = *(void **)((u8 *)moby + 0xAC);
    if (*(s32 *)((u8 *)vars + 0x250) <= 0) {
        line = rand_pick_no_repeat((s32 *)((u8 *)vars + 0x24C), 2, 0x2B0C, 0x2B0D);
        *(s32 *)((u8 *)vars + 0x218) = line;
        if (line >= 0) {
            *(s32 *)((u8 *)vars + 0x250) = game_frame_count;
            *(s32 *)((u8 *)vars + 0x21C) = game_frame_count;
            func_L00_005C9638(*(s16 *)((u8 *)vars + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
