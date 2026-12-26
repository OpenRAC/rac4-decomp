#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x410];
    u8 player_names[10][16];
    u8 pad4B0[0x360];
    s32 player_ids[10];
} MatchRoster;

typedef struct {
    u8 pad0[0x260];
    char player_names[10][16];
    s32 player_ids[10];
    s32 slot_order[10];
} MatchResultsRanking;

extern char *libc_strcpy(char *, char *);
extern s32 match_results_menu_sorts_after(u8 *, s32, s32);
extern MatchRoster match_results_short[];

/* Returns the match record that holds the player names and ids. */
static inline MatchRoster *roster(void) {
    return match_results_short;
}

/* Copies the ten player names and ids into the screen, with -1 for empty slots, then sorts the
   slot order for the results table. */
void match_results_menu_sort_players(MatchResultsRanking *menu) {
    s32 i;
    s32 j;
    s32 swap;
    u8 *name;

    for (i = 0; i < 10; i++) {
        name = roster()->player_names[i];
        if (*name != 0) {
            menu->player_ids[i] = roster()->player_ids[i];
            libc_strcpy(menu->player_names[i], (char *)name);
        } else {
            menu->player_ids[i] = -1;
            menu->player_names[i][0] = 0;
        }
        menu->slot_order[i] = i;
    }
    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (match_results_menu_sorts_after((u8 *)menu, menu->slot_order[i], menu->slot_order[j]) != 0) {
                swap = menu->slot_order[i];
                menu->slot_order[i] = menu->slot_order[j];
                menu->slot_order[j] = swap;
            }
        }
    }
}
