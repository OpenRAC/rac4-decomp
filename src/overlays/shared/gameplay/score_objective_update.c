#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 func_L00_005BC9B8(void *);
extern s32 func_L00_005C9F50(s32);
extern void hud_counter_show_default(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 challenge_check_result(u8 *object);
extern s32 mission_moby_take_out_if_marked(void *arg0);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void func_00580010(s32 arg0, s32 arg1, s32 arg2);
extern void score_objective_init(void *arg0);
extern s32 game_state;
extern s32 game_difficulty;
extern s32 is_multiplayer;
extern s32 local_play_mode;

/* Updates the score objective's timers, shows the score and goal (also for the second player in
   split screen) and the double-points time, and advances to state 2 when told to. */
void score_objective_update(u8 *moby) {
    u8 *vars;
    u8 *goals;
    s32 var_v0;

    if (game_state != 2 && mission_moby_take_out_if_marked(moby) == 0) {
        if (moby[0x20] == 0) {
            score_objective_init(moby);
        }
        vars = *(u8 **)(moby + 0xAC);
        func_L00_005BC9B8(vars + 0x90);
        if (*(s16 *)(vars + 0x8C) != -1) {
            func_L00_005BC9B8(vars + 0x8E);
        }
        if (moby[0x20] == 1) {
            if (challenge_check_result(moby) != 0) {
                moby_set_state_level(moby, 2, -1);
            }
        }
        goals = vars + 0x74;
        hud_counter_show_default(0, func_L00_005C9F50(0x255C), *(s32 *)(vars + 0x88), *(s32 *)(goals + (game_difficulty << 2)));
        if (*(s16 *)(vars + 0x90) != 0) {
            func_00580010(0, func_L00_005C9F50(0x255E), *(s16 *)(vars + 0x90));
            var_v0 = is_multiplayer;
        } else {
            var_v0 = is_multiplayer;
        }
        if (var_v0 == 0 && local_play_mode == 1) {
            hud_counter_show_default(1, func_L00_005C9F50(0x255C), *(s32 *)(vars + 0x88), *(s32 *)(goals + (game_difficulty << 2)));
            if (*(s16 *)(vars + 0x90) != 0) {
                func_00580010(1, func_L00_005C9F50(0x255E), *(s16 *)(vars + 0x90));
            }
        }
    }
}
