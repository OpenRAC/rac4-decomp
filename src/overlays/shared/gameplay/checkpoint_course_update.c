#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005BC9B8(void *p);
extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void hud_counter_show_default(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 challenge_check_result(u8 *object);
extern s32 mission_moby_take_out_if_marked();
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void checkpoint_course_init(void *p);
extern void func_00587E08(s32, s32, s16);
extern s32 game_state;
extern s32 current_level;
extern s32 current_challenge_id;
extern u16 D_001F6788[];
extern s32 is_multiplayer;
extern s32 local_play_mode;

/* Runs a timed checkpoint course: in state 1 counts the timer down, plays a warning sound each
   second near the end and each minute, ends the course when a check on the moby passes, and
   draws the count and time on the HUD (on both views in split screen). */
void checkpoint_course_update(void *moby) {
    u8 *pvars;
    s16 frames_left;

    if (game_state != 2 && mission_moby_take_out_if_marked() == 0) {
        if (((u8 *)moby)[0x20] == 0) {
            checkpoint_course_init(moby);
        }
        pvars = *(u8 **)((u8 *)moby + 0xAC);
        if (((u8 *)moby)[0x20] == 1) {
            if (current_level != 2 || current_challenge_id != 4 || D_001F6788[0] != 0) {
                if (func_L00_005BC9B8(pvars + 0x84) != 0) {
                    func_L00_0066D220(1, 0x130, moby);
                } else {
                    frames_left = *(s16 *)(pvars + 0x84);
                    if ((*(s16 *)(pvars + 0x86) * 0x3C >= frames_left && frames_left % 60 == 0) || frames_left % 3600 == 0) {
                        func_L00_0066D220(0, 0x130, moby);
                    }
                }
            }
            if (challenge_check_result((u8 *)moby) != 0) {
                moby_set_state_level((u8 *)moby, 2, -1);
            }
        }
        hud_counter_show_default(0, func_L00_005C9F50(0x255C), pvars[0x89], pvars[0x8A]);
        func_00587E08(0, func_L00_005C9F50(0x255D), *(s16 *)(pvars + 0x84));
        if (is_multiplayer == 0 && local_play_mode == 1) {
            hud_counter_show_default(1, func_L00_005C9F50(0x255C), pvars[0x89], pvars[0x8A]);
            func_00587E08(1, func_L00_005C9F50(0x255D), *(s16 *)(pvars + 0x84));
        }
    }
}
