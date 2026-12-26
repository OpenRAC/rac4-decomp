/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xE0 - 0x21];
    vu0_q speed;
} Moby;

typedef struct {
    u8 pad00[0xA8];
    Moby *body;
    Moby *shadow;
    Moby *placed_item;
    Moby *held_moby;
} MenuPreview;

extern MenuPreview menu_preview;
extern void menu_preview_spin_moby(Moby *, vu0_q);
extern void menu_preview_place_item(Moby *);
extern void moby_hold_before_camera(Moby *);

/* Moves the menu's objects; the first two go apart while both are there. */
void menu_preview_update_mobys(void) {
    vu0_q step = vu0_zero();

    if (menu_preview.shadow != 0 && menu_preview.shadow->state != 0xFE && menu_preview.shadow->state != 0xFD) {
        step = vu0_scale_xyz(menu_preview.body->speed, vu0_const_x(0x3ECCCCCD));
        menu_preview_spin_moby(menu_preview.shadow, vu0_neg_xyz(step));
    }
    menu_preview_spin_moby(menu_preview.body, step);
    menu_preview_place_item(menu_preview.placed_item);
    moby_hold_before_camera(menu_preview.held_moby);
}
