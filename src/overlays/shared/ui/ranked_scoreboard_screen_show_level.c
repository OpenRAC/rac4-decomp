#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 ranked_scoreboard_screen_get_level();
s32 func_00699138(s32);
s32 func_0069DC48(s32);
s32 func_0069DC90();
s32 func_0069DE78(s32);
extern s32 ranked_scoreboard_user_mask[];
#define D_3095B0 (D_0030F450[0])

/* Marks a player in the user mask of the screen `ranked_scoreboard_screen_get_level` returns, first showing that
   screen on GUI page 4 if the mask was empty. */
void ranked_scoreboard_screen_show_level(s32 player) {
    s32 previous_context;

    if (D_3095B0 == 0) {
        previous_context = func_0069DC90();
        func_0069DC48(4);
        func_00699138(ranked_scoreboard_screen_get_level());
        func_0069DE78(ranked_scoreboard_screen_get_level());
        func_0069DC48(previous_context);
    }
    D_3095B0 |= 1 << player;
}
