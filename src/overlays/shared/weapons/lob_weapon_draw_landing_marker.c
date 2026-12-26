#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct LandingMarkerHeroCalls { u8 pad[0x4C]; s32 (*get_view_index)(void *); } LandingMarkerHeroCalls;

extern s32 current_view;
extern void weapon_landing_marker_draw(void *, void *, s32, s32, void *, f32);
extern void *hero_if_local(void *);
extern s32 ui_player_widgets_create_level(s32);

/* Draw callback of the thrown weapon: when the holder's view is the current one and the
   predicted throw hits, draws a marker at the landing point with its surface direction. */
void lob_weapon_draw_landing_marker(u8 *moby) {
    u8 *vars;
    u8 *hero;
    if (moby != 0 && moby[0x20] != 0xFE && moby[0x20] != 0xFD) {
        vars = *(u8 **)(moby + 0xAC);
        if (vars != 0) {
            hero = *(u8 **)(vars + 0x40);
            if (hero != 0 && hero[0x266D] != 0
                && (*(LandingMarkerHeroCalls **)(hero + 0x14))->get_view_index(hero) == current_view
                && *(s32 *)(vars + 0x34) != 0
                && *(f32 *)(hero + 0x2E20) > 0.0f) {
                s32 state = *(s32 *)(hero + 0x25CC);
                if (state != 0x17) {
                    if (state != 0x18) {
                        if (state != 0x19) {
                            if (state != 0x1A) {
                                if (ui_player_widgets_create_level((*(LandingMarkerHeroCalls **)(hero + 0x14))->get_view_index(hero)) == 0) {
                                    weapon_landing_marker_draw(vars, vars + 0x10, 0, 1, hero_if_local(hero), 1.0f);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
