/* cflags: -O2 -G8 */
#include "common.h"
#include "pal/tracked_moby.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Hero {
    u8 pad0[0x2E20];
    f32 health;
} Hero;

PalTrackedMoby *announcer_moby = 0;
extern s32 game_state;
extern s32 message_playback_state[];
extern s16 D_0024AE4C[];
extern Hero *local_hero_get_pal(s32);
extern s32 func_L00_005A1078(void);
extern s32 timer_tick_pal(void *);
extern s32 func_L01_0049C140(PalTrackedMoby *);
extern void announcer_play_comment(PalTrackedMoby *);

/* Updates the active announcer moby: runs its two pause timers, plays a comment when allowed and
   records both players' health. */
void announcer_update(PalTrackedMoby *moby) {
    PalTrackedMobyVars *vars;
    PalTrackedMoby *active;
    u8 t;

    vars = moby->variables;
    if (func_L01_0049C140(moby) != 0) {
        return;
    }
    active = announcer_moby;
    if (active != moby) {
        return;
    }
    if ((u32)(game_state - 1) < 2) {
        return;
    }
    if (func_L00_005A1078() != 0) {
        return;
    }
    t = active->unk20;
    if (t == 1 && timer_tick_pal(&vars->unk20) != 0) {
        timer_tick_pal(&vars->unk2C);
        if (message_playback_state[0] != t && D_0024AE4C[0] <= 0) {
            if (vars->unk2C <= 0) {
                announcer_play_comment(active);
            }
        } else if (vars->unk2C < 250) {
            vars->unk2C = 250;
        }
    }
    vars->unk18 = local_hero_get_pal(0)->health;
    vars->unk1C = local_hero_get_pal(1)->health;
}
