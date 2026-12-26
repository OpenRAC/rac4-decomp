#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Score {
    s32 f0;
    s32 time;
    u8 f8;
    u8 completions;
    u8 best_difficulty;
    u8 fB;
} Score;

typedef struct Progress {
    Score scores[64];
    s32 tail;
} Progress;

typedef struct Vars {
    s32 watched_moby_index;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0xE];
    u8 xBE;
} Moby;

extern u8 *moby_array;
extern s32 current_level;
extern s32 completed_mission_index;
extern s32 game_difficulty;
extern s32 mission_complete_active;
extern s32 game_state;
extern s32 D_0021E744;
extern u8 D_0021DDB4;
extern Progress level_progress[];
extern s32 mission_complete_popup_queue[];

extern void mission_complete_hold_object(Moby *);
extern void challenge_reset_death_count(void);
extern void challenge_progress_refresh(void);
extern void func_00474368(void *, s32, s32);
extern s32 scene_fade_in_advance(f32);
extern void popup_queue_push(void *, s32);
extern s32 popup_queue_show_next_pal(void *);
extern void game_state_request(s32, s32, s32, s32, s32);
extern void overlay_open_with_callback(s32, s32, void (*)());
extern void mission_complete_apply_choice();
extern void ui_player_open_menu_page(s32, s32);

static inline s32 first_time(Moby *m) {
    s32 f = m->xBE;

    if ((f ^ 1) & 1) {
        m->xBE = f | 1;
        return 1;
    }
    return 0;
}

/* Once the watched moby is flagged, counts a completion of the current level in its progress
   record with the difficulty, then steps through popups and a state change before loading an
   overlay. */
void mission_complete_update(Moby *moby) {
    Vars *pvars;
    s32 difficulty_rank;

    if (moby->state == 0) {
        mission_complete_hold_object(moby);
    }
    pvars = moby->vars;
    switch (moby->state) {
    case 1:
        if (!((moby_array + (pvars->watched_moby_index << 8))[0xBE] & 4)) {
            break;
        }
        challenge_reset_death_count();
        if (level_progress[(current_level - 1) % 20].scores[completed_mission_index].completions < 0xFF) {
            level_progress[(current_level - 1) % 20].scores[completed_mission_index].completions++;
        }
        difficulty_rank = game_difficulty + 1;
        if (level_progress[(current_level - 1) % 20].scores[completed_mission_index].best_difficulty < difficulty_rank) {
            level_progress[(current_level - 1) % 20].scores[completed_mission_index].best_difficulty = difficulty_rank;
        }
        challenge_progress_refresh();
        func_00474368(moby, 2, -1);
        mission_complete_active = 1;
        break;
    case 2:
        if (scene_fade_in_advance(0.033333335f) != 0) {
            func_00474368(moby, 3, -1);
        }
        break;
    case 3:
        if (first_time(moby)) {
            popup_queue_push(mission_complete_popup_queue, 0x15);
        }
        if (popup_queue_show_next_pal(mission_complete_popup_queue) == 0) {
            func_00474368(moby, 4, -1);
        }
        break;
    case 4:
        if (first_time(moby)) {
            game_state_request(9, 1, 0, 0, 0);
        }
        if (game_state != 9 && D_0021E744 != 9) {
            func_00474368(moby, 5, -1);
        }
        break;
    case 5:
        if (first_time(moby)) {
            popup_queue_push(mission_complete_popup_queue, 0x16);
        }
        if (popup_queue_show_next_pal(mission_complete_popup_queue) == 0) {
            func_00474368(moby, 6, -1);
        }
        break;
    case 6:
        if (game_state == 0 && D_0021E744 == -2 && D_0021DDB4 == 0) {
            overlay_open_with_callback(0x582, 3, mission_complete_apply_choice);
        }
        break;
    case 7:
        if (game_state == 0 && D_0021E744 == -2 && D_0021DDB4 == 0) {
            ui_player_open_menu_page(0, 8);
        }
        break;
    }
}
