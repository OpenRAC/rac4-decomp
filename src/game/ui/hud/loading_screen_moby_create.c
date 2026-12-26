#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x70];
    f32 scale;
} Moby;

extern void hud_moby_delete_all(void);
extern void hud_moby_set_window(s32, s32, s32, s32);
extern Moby *hud_moby_create(s32, s32, vu0_q *);
extern void gui_moby_animate_and_draw(Moby *);
extern void moby_update_pose(Moby *);
extern void moby_update_bounds(Moby *);
extern u8 widescreen_enabled[];

/* Sets up the view and puts the model into it, a little higher on a wide screen. */
void loading_screen_moby_create(void) {
    vu0_q place, xy;
    Moby *moby;

    hud_moby_delete_all();
    hud_moby_set_window(0xC8, 0x1F4, 0, 0x190);
    xy = vu0_pair_const_q(0xC0000000, 0x3EB851EC);
    place = pcpyld_asm(vu0_pair_const_q(0xBF59999A, 0), xy);
    if (widescreen_enabled[0] != 0) {
        place = pcpyld_asm(vu0_pair_const_q(0xBF333333, 0), xy);
    }
    moby = hud_moby_create(0, 0x255D, &place);
    moby->scale *= 0.35f;
    gui_moby_animate_and_draw(moby);
    moby_update_pose(moby);
    moby_update_bounds(moby);
}
