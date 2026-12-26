/* cflags: */
/* C from the PAL source src/pal/game/weapons/mine_launcher_draw_ribbons.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { char _p0[0xAC]; u8 *fAC; } Type1;

extern s32 D_00221288;
extern char mine_launcher_beam_ribbon_style[];
extern char mine_launcher_ribbon_style[];
extern void ribbon_draw(void *, void *, s32, void *, f32);
extern void mine_launcher_flash_beams(Type1 *);

// Initialises the five blocks of the object's data from two templates.
void mine_launcher_draw_ribbons(Type1 *o) {
    u8 *d = o->fAC;

    ribbon_draw(&D_00221288, d + 0x110, 2, mine_launcher_beam_ribbon_style, 1.0f);
    ribbon_draw(&D_00221288, d + 0x190, 2, mine_launcher_beam_ribbon_style, 1.0f);
    ribbon_draw(&D_00221288, d + 0x210, 2, mine_launcher_beam_ribbon_style, 1.0f);
    mine_launcher_flash_beams(o);
    ribbon_draw(&D_00221288, d + 0x390, 2, mine_launcher_ribbon_style, 1.0f);
    ribbon_draw(&D_00221288, d + 0x410, 2, mine_launcher_ribbon_style, 1.0f);
}
