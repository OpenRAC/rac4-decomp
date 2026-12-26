#include "common.h"
#include "pal/player_slots.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x6C];
    s32 goal;
    s32 seconds;
    s32 area;
    s32 test;
    s32 requireAll;
    s32 count;
    s32 timer;
} Vars;

extern s32 game_state, current_level, current_mission;
extern s32 multiplayer_match_mode, coop_campaign_active;
u8 *active_challenge_objective = NULL;
extern s32 mission_moby_take_out_if_marked(void *);
extern s32 challenge_objective_init(void *);
extern s32 area_contains_point(vu0_q, s32);
extern s32 cuboid_contains_point(void *, s32, s32);
extern void challenge_objective_count_hit(void *, s32);
extern const char *text_get(s32);
extern void hud_counter_show_default(s32, s32, s32, s32);
extern void hud_popup_show_time_default(s32, s32, s32);
extern s32 challenge_check_result(void *);
extern void hero_remove_withheld_weapons(void *);
extern void weapon_withheld_list_clear(void *);
extern void moby_set_state(void *, u8, s32);

/* Whether a player is in the objective's area and passes its second test; either is skipped when
   set to -1. */
static inline s32 inside(u8 *p, Vars *v)
{
    u8 result = 0;
    if ((v->area == -1 || area_contains_point(*(vu0_q *)(p + 0xA0), v->area)) &&
        (v->test == -1 || cuboid_contains_point(p + 0xA0, v->test, 0))) {
        result = 1;
    }
    return result;
}

/* Update the active objective and its per-player HUD counters. */
void challenge_objective_update(u8 *moby)
{
    Vars *v;
    u8 *p;
    s32 i;
    s32 active;
    if (game_state == 2 || mission_moby_take_out_if_marked(moby) || challenge_objective_init(moby)) return;
    v = *(Vars **)(moby + 0xAC);
    if ((current_level == 1 || current_level == 21) && current_mission == 25) {
        u8 *other;
        s32 j;
        for (j = 0, other = hero_pointers[0]; j < PAL_PLAYER_SLOT_COUNT; other = hero_pointers[++j]) {
            if (other) {
                *(f32 *)(other + 0x2E24) *= 10.0f;
                *(f32 *)(other + 0x2E28) *= 10.0f;
            }
        }
    }
    if (moby[0x20] != 1) return;
    active = 0;
    for (i = 0, p = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT; p = hero_pointers[++i]) {
        if (p) {
            if ((u8)inside(p, v)) active = 1;
            else if (v->requireAll) {
                active = 0;
                break;
            }
        }
    }
    challenge_objective_count_hit(moby, active);
    if (active) {
        if (v->goal >= 0) {
            hud_counter_show_default(0, (s32)text_get(0x25A9), v->count < v->goal ? v->count : v->goal, v->goal);
            if (!multiplayer_match_mode && coop_campaign_active == 1)
                hud_counter_show_default(1, (s32)text_get(0x25A9), v->count < v->goal ? v->count : v->goal, v->goal);
        }
        if (v->seconds >= 0) {
            hud_popup_show_time_default(0, (s32)text_get(0x255D), v->timer);
            if (!multiplayer_match_mode && coop_campaign_active == 1)
                hud_popup_show_time_default(1, (s32)text_get(0x255D), v->timer);
        }
    }
    if (challenge_check_result(moby)) {
        s32 j;
        u8 *last = NULL;
        for (j = 0, p = hero_pointers[0]; j < PAL_PLAYER_SLOT_COUNT; p = hero_pointers[++j]) {
            if (p) {
                hero_remove_withheld_weapons(p);
                last = p;
            }
        }
        if (last) weapon_withheld_list_clear(last);
        active_challenge_objective = NULL;
        moby_set_state(moby, 2, -1);
    }
}
