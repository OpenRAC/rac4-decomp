/* cflags: -O2 -G8 */
#include "common.h"

#include "pal/score_display.h"
#include "pal/player_slots.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
extern Opts *match_rules;

extern Net *match_setup_l00;
extern s32 *hero_count_ptr;
u8 match_hud_initialized = 0;

extern void *libc_memset(void *, s32, s32);
/* These two PAL wrappers forward their arguments to the score setters. */
extern void ui_ranked_list_set_limit_forward(s32);
extern void ui_ranked_list_add_forward(s32, s32);
extern s32 func_00512748(u8 *);
extern void ui_overlays_request_forward(s32, u32, s32);

/* Once per match, sends the score limit for the mode and each player's side to the overlays and
   turns on the local overlays. */
void match_hud_init(void)
{
    s32 i;
    s32 mask;

    if (match_hud_initialized)
        return;
    match_hud_initialized = 1;
    mask = 0x40;
    if (match_setup_l00->game_mode) {
        mask = 0x200;
        if (match_setup_l00->game_mode == 3) {
            if (match_rules->x1D) {
                ui_ranked_list_set_limit_forward((s8)match_rules->x1D * 30);
            } else if (match_rules->team_play) {
                s32 counts[PAL_PLAYER_SLOT_COUNT];
                s32 factor;
                s32 largest = 1;
                s32 i;

                libc_memset(counts, 0, sizeof(counts));
                for (i = 0; i < PAL_PLAYER_SLOT_COUNT; i++) {
                    if (match_setup_l00->x104[i] != 0xFF && hero_list[i]) {
                        s32 team = ((Pl *)hero_list[i])->team;
                        if (++counts[team] > largest)
                            largest = counts[team];
                    }
                }
                factor = largest * 60;
                ui_ranked_list_set_limit_forward(((s8 *)match_rules)[0x18] * factor);
            } else {
                ui_ranked_list_set_limit_forward(((s8 *)match_rules)[0x18] * 60);
            }
        } else if (match_rules->x19) {
            ui_ranked_list_set_limit_forward((s8)match_rules->x19);
        } else if (match_rules->x1A) {
            ui_ranked_list_set_limit_forward((s8)match_rules->x1A);
        }
    }

    {
        s32 i;
        u8 team_added[PAL_PLAYER_SLOT_COUNT];
        libc_memset(team_added, 0, sizeof(team_added));
        for (i = 0; i < PAL_PLAYER_SLOT_COUNT; i++) {
            if (match_setup_l00->x104[i] != 0xFF && hero_list[i] &&
                !team_added[func_00512748(hero_list[i])] && hero_list[i][0x266D]) {
                ui_ranked_list_add_forward(func_00512748(hero_list[i]), hero_list[i][0x266D] != 0);
                team_added[func_00512748(hero_list[i])] = 1;
            }
        }
        for (i = 0; i < PAL_PLAYER_SLOT_COUNT; i++) {
            if (match_setup_l00->x104[i] != 0xFF && hero_list[i] &&
                !team_added[func_00512748(hero_list[i])]) {
                ui_ranked_list_add_forward(func_00512748(hero_list[i]), hero_list[i][0x266D] != 0);
                team_added[func_00512748(hero_list[i])] = 1;
            }
        }
    }
    for (i = 0; i < *hero_count_ptr; i++)
        ui_overlays_request_forward(i, mask, 1);
}
