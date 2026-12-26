#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Vars {
    u8 pad0[0x6C];
    s32 group_id;
    s32 default_seconds;
    s32 time_limit_seconds[5];
    s32 default_percent;
    s32 target_percent[5];
    s32 total_count;
    u8 padA4[4];
    s32 count;
    s32 frames_left;
    s32 xB0;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xF];
    u8 update_distance;
    u8 x31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x76];
    Vars *vars;
    u8 padB0[0xE];
    u8 entered;
} Moby;

extern s32 game_state;
extern s32 game_difficulty;
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;
extern Moby *hero_pointers[10];

extern s32 mission_moby_take_out_if_marked(void *);
extern s32 timed_kill_objective_count_mobys(s32);
extern void func_L00_00714A30(void *);
extern s32 timer_tick_pal(s32 *);
extern void sound_play_moby_pal(s32 a, s32 b, Moby *m);
extern s32 challenge_check_result(Moby *m);
extern void func_00474368(Moby *m, s32 a, s32 b);
extern s32 text_get(s32 id);
extern void hud_counter_show_default(s32 a, s32 b, s32 c, s32 d);
extern void hud_popup_show_time_default(s32 a, s32 b, s32 c);
extern void hero_remove_withheld_weapons_pal(Moby *);
extern void weapon_withheld_list_clear(Moby *);

/* Updates a timed objective controller: counts down its time limit with beeps, shows the timer
   and the count against a per-difficulty target on the HUD, and when `challenge_check_result` reports
   the end, removes withheld weapons from the heroes and leaves state 1. */
void timed_kill_objective_update(Moby *moby) {
    Vars *vars;
    s32 first;
    s32 i;
    s32 j;
    s32 k;
    s32 target_count;
    Moby *hero;
    Moby *last_hero;

    if (game_state == 2) {
        return;
    }
    if (mission_moby_take_out_if_marked(moby) != 0) {
        return;
    }
    vars = moby->vars;
    switch (moby->state) {
    case 0:
        if ((moby->entered ^ 1) & 1) {
            moby->entered |= 1;
            first = 1;
        } else {
            first = 0;
        }
        if (first != 0) {
        moby->update_distance = 0xFF;
        vars->total_count = timed_kill_objective_count_mobys(vars->group_id);
        if (vars->time_limit_seconds[0] == 0) {
            for (j = 0; j < 5; j++) {
                vars->time_limit_seconds[j] = vars->default_seconds;
            }
        }
        vars->frames_left = (f32)vars->time_limit_seconds[game_difficulty] * 50.0f;
        func_L00_00714A30(moby);
        if (vars->target_percent[0] == 0) {
            for (k = 0; k < 5; k++) {
                vars->target_percent[k] = vars->default_percent;
            }
        }
        vars->xB0 = 1;
        moby->x31 = 0;
        moby->mode_flags |= 1;
        } else {
            func_00474368(moby, 1, -1);
        }
        break;
    case 1:
        if (timer_tick_pal(&vars->frames_left) != 0) {
            sound_play_moby_pal(1, 0x130, moby);
        } else if ((vars->frames_left < 501 && vars->frames_left % 50 == 0) || vars->frames_left % 3000 == 0) {
            sound_play_moby_pal(0, 0x130, moby);
        }
        target_count = (f32)vars->total_count * (f32)vars->target_percent[game_difficulty] / 100.0f + 0.5f;
        hud_popup_show_time_default(0, text_get(0x255D), vars->frames_left);
        hud_counter_show_default(0, text_get(0x255C), vars->count, target_count);
        if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
            hud_popup_show_time_default(1, text_get(0x255D), vars->frames_left);
            hud_counter_show_default(1, text_get(0x255C), vars->count, target_count);
        }
        if (challenge_check_result(moby) != 0) {
            last_hero = NULL;
            for (i = 0, hero = hero_pointers[0]; i < 10; hero = hero_pointers[++i]) {
                if (hero != NULL) {
                    hero_remove_withheld_weapons_pal(hero);
                    last_hero = hero;
                }
            }
            if (last_hero != NULL) {
                weapon_withheld_list_clear(last_hero);
            }
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        break;
    }
}
