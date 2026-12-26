/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_color.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct FlashHero FlashHero;
typedef struct { u8 pad[0x4C]; void *(*get)(FlashHero *); } Methods;
struct FlashHero {
    u8 pad[0x14];
    Methods *methods;
    u8 pad18[0x88];
    vu0_q pos;
    u8 padB0[0x25BD];
    u8 active;
};
extern FlashHero *hero_pointers_l01[];
extern void *current_view;
extern u8 quad_corners_l01;
extern struct { u8 pad[0x150]; s16 width, height; } display_settings;
extern void gs_set_register_cached(u8 *, int, int, int);
extern void draw_screen_rect(int, int, int, int, u64);

/* Draws a full-screen white flash in the current view when the hero of that view is within 15
   units of the moby. */
void blast_screen_flash_draw(vu0_q *moby_vectors)
{
    vu0_q scratch[2], ones;
    FlashHero *hero;
    int i;
    ones = vu0_ones();
    hero = hero_pointers_l01[0];
    for (i = 0; i < 10; hero = hero_pointers_l01[++i]) {
        if (hero && hero->active && hero->methods->get(hero) == current_view) {
            vu0_q offset = vu0_sub_xyz(hero->pos, moby_vectors[1]);
            offset = vu0_mul(offset, offset);
            scratch[1] = vu0_sqrt_x(&scratch[0], vu0_reduce_xyz(offset, ones));
            if (vu0_read_x(scratch[1]) < 15.0f) {
                gs_set_register_cached(&quad_corners_l01, 0x42, 0x48, 0);
                draw_screen_rect(0, display_settings.height, 0, display_settings.width, (s32)(ee_rgb(128, 128, 128) | ee_alpha(128)));
            }
        }
    }
}
