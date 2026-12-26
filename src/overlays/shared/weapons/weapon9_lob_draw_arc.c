#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct H H;
typedef struct VT { char _p0[0x4C]; s32 (*f4C)(H *); } VT;
struct H { char _p0[0x14]; VT *f14; char _p18[0x25CC - 0x18]; s32 f25CC; char _p25D0[0x266D - 0x25D0]; u8 f266D; char _p266E[0x2E20 - 0x266E]; f32 f2E20; };
typedef struct LobWeaponVars { char _p0[0x30]; s32 f30; char _p34[0x40 - 0x34]; H *owner; char _p44[0x4E - 0x44]; u8 f4E; } LobWeaponVars;
typedef struct O { char _p0[0x20]; u8 f20; char _p21[0xAC - 0x21]; LobWeaponVars *fAC; } O;
extern s32 current_view;
extern void *hero_if_local(H *);
extern s32 ui_player_widgets_create_level(s32);
extern void weapon_landing_marker_draw(f32, LobWeaponVars *, void *, s32, s32, void *);
/* Draw callback: when the moby's holder is a local player in the current view, aiming and in a
   suitable state, draws the weapon's predicted path. */
void weapon9_lob_draw_arc(O *moby) {
    LobWeaponVars *vars;
    H *hero;
    if (moby != NULL && moby->f20 != 0xFE && moby->f20 != 0xFD) {
        vars = moby->fAC;
        if (vars != NULL) {
            hero = vars->owner;
            if (hero != NULL && hero->f266D != 0 && hero->f14->f4C(hero) == current_view && vars->f30 != 0 && hero->f2E20 > 0.0f) {
                s32 hero_state = hero->f25CC;
                if (hero_state != 0x17) {
                    if (hero_state != 0x18) {
                        if (hero_state != 0x19) {
                            if (hero_state != 0x1A) {
                                if (ui_player_widgets_create_level(hero->f14->f4C(hero)) == 0 && vars->f4E == 0) {
                                    weapon_landing_marker_draw(1.0f, vars, (char *)vars + 0x10, 0, 1, hero_if_local(hero));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
