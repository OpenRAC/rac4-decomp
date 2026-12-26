#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 map_screen_get_level(s32);
void map_shared_screen_show_level();
s32 func_00699138(s32);
s32 func_0069DC48(s32);
s32 func_0069DC90();
s32 func_0069DE78(s32);
extern s32 map_screen_player_mask[];
#define D_307B30 (D_0030E960[0])

/* Shows a player's map screen: shows the shared screen on first use, marks the player in the
   screen mask, then starts and queues the player's own screen on their GUI page. */
void map_screen_show_level(s32 player) {
    s32 previous_context;

    if (D_307B30 == 0) {
        map_shared_screen_show_level();
    }
    D_307B30 |= 1 << player;
    previous_context = func_0069DC90();
    func_0069DC48(player);
    func_00699138(map_screen_get_level(player));
    func_0069DE78(map_screen_get_level(player));
    func_0069DC48(previous_context);
}
