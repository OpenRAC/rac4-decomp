/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Camera;

extern Camera *hud_moby_get(s32);
extern u8 widescreen_enabled[];
extern s32 is_online_game;
extern s32 D_0021EDD8;

/* Moves a view's offset to (across, up), its y left as it is. */
static __inline__ void place(vu0_q *offset, vu0_q across, vu0_q up) {
    *offset = vu0_set_x(*offset, across);
    *offset = vu0_set_z(*offset, up);
}

/* Puts the view of the first player, and of the second in a split screen, at the offset for screen $4. */
void skin_menu_place_views(s32 screen) {
    Camera *camera = hud_moby_get(0);
    f32 x = -2.2f;
    f32 far_x = -2.0f;
    f32 z = -0.6f;

    if (widescreen_enabled[0] != 0) {
        x = -3.0f;
        far_x = -2.6f;
        z = -0.65f;
    }
    if (screen == 12) {
        vu0_q across = vu0_float_x(x);
        vu0_q up = vu0_const_x(0xBF333333);

        place(&camera->f10, across, up);
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            Camera *second = hud_moby_get(1);

            place(&second->f10, across, up);
        }
    } else {
        vu0_q across = vu0_float_x(far_x);
        vu0_q up = vu0_float_x(z);

        place(&camera->f10, across, up);
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            Camera *second = hud_moby_get(1);

            place(&second->f10, across, up);
        }
    }
}
