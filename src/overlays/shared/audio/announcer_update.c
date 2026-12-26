/* cflags: -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct AnnouncerVars {
    u8 pad0[0x18];
    f32 last_health_p1;
    f32 last_health_p2;
    s32 pause_timer[3];
    s32 health_pause_timer;
} AnnouncerVars;

typedef struct Announcer {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    AnnouncerVars *vars;
} Announcer;

typedef struct Hero {
    u8 pad0[0x2E20];
    f32 health;
} Hero;

Announcer *announcer_moby = 0;
extern s32 game_state;
extern s32 message_playback_state[];
extern s16 D_0024AD4C[];
extern Hero *func_006658C0(s32);
extern s32 func_L00_005A00F8(void);
extern s32 func_L00_005BC980(void *);
extern s32 func_L01_0049A8F0(Announcer *);
extern void announcer_play_comment(Announcer *);

/* Updates the active announcer moby: runs its two pause timers, plays a comment when allowed and
   records both players' health. */
void announcer_update(Announcer *moby) {
    AnnouncerVars *vars;
    Announcer *active;
    u8 t;

    vars = moby->vars;
    if (func_L01_0049A8F0(moby) != 0) {
        return;
    }
    active = announcer_moby;
    if (active != moby) {
        return;
    }
    if ((u32)(game_state - 1) < 2) {
        return;
    }
    if (func_L00_005A00F8() != 0) {
        return;
    }
    t = active->state;
    if (t == 1 && func_L00_005BC980(&vars->pause_timer) != 0) {
        func_L00_005BC980(&vars->health_pause_timer);
        if (message_playback_state[0] != t && D_0024AD4C[0] <= 0) {
            if (vars->health_pause_timer <= 0) {
                announcer_play_comment(active);
            }
        } else if (vars->health_pause_timer < 300) {
            vars->health_pause_timer = 300;
        }
    }
    vars->last_health_p1 = func_006658C0(0)->health;
    vars->last_health_p2 = func_006658C0(1)->health;
}
