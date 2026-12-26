/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Panel;

extern u8 widescreen_enabled[];
extern s32 is_online_game;
extern s32 D_0021EE58;
extern Panel *hud_moby_get_pal(s32);

/* Moves a panel to (across, up), its y left as it is. */
static __inline__ void place(vu0_q *offset, vu0_q across, vu0_q up) {
    *offset = vu0_set_x(*offset, across);
    *offset = vu0_set_z(*offset, up);
}

/* Places the panel of a menu for the current screen shape, and the second player's panel with it. */
void skin_menu_place_views(s32 menu) {
    Panel *first = hud_moby_get_pal(0);
    Panel *second = hud_moby_get_pal(1);
    f32 wide, left, depth;


    if (first == NULL) {
        return;
    }
    wide = -2.2f;
    left = -2.0f;
    depth = -0.6f;
    if (widescreen_enabled[0]) {
        wide = -3.0f;
        left = -2.6f;
        depth = -0.65f;
    }
    if (menu == 12) {
        vu0_q across = vu0_float_x(wide);
        vu0_q up = vu0_const_x(0xBF333333);

        place(&first->position, across, up);
        if (is_online_game == 0 && D_0021EE58 == 1 && second != NULL) {
            place(&second->position, across, up);
        }
    } else {
        vu0_q across = vu0_float_x(left);
        vu0_q up = vu0_float_x(depth);

        place(&first->position, across, up);
        if (is_online_game == 0 && D_0021EE58 == 1 && second != NULL) {
            place(&second->position, across, up);
        }
    }
}
