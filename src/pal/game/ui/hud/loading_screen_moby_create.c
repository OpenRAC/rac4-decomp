#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x70];
    f32 scale;
} Moby;

extern void hud_moby_delete_all_pal(void);
extern void hud_moby_set_window_pal(s32, s32, s32, s32);
extern Moby *hud_moby_create(s32, s32, vu0_q *);
extern void gui_moby_animate_and_draw(Moby *);
extern void moby_update_pose_pal(Moby *);
extern void moby_update_bounds(Moby *);
extern u8 widescreen_enabled[];

/* Sets up the view and puts the model into it, a little higher on a wide screen. */
void loading_screen_moby_create(void) {
    vu0_q place, xy;
    Moby *moby;

    hud_moby_delete_all_pal();
    hud_moby_set_window_pal(0xC8, 0x1F4, 0, 0x1BF);
    xy = vu0_pair_const_q(0xC0000000, 0x3EB851EC);
    place = pcpyld_asm(vu0_pair_const_q(0xBF4CCCCD, 0), xy);
    if (widescreen_enabled[0] != 0) {
        place = pcpyld_asm(vu0_pair_const_q(0xBF1EB852, 0), xy);
    }
    moby = hud_moby_create(0, 0x255D, &place);
    moby->scale *= 0.35f;
    gui_moby_animate_and_draw(moby);
    moby_update_pose_pal(moby);
    moby_update_bounds(moby);
}
