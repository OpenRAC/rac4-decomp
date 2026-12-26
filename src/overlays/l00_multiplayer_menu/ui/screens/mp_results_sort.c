#include "common.h"
#include "names/core.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern char *libc_strcpy(char *, char *);

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 winning_team;
    u8 pad20[0x3F0];
    u8 player_names[10][16];
} MatchResults;

typedef struct {
    u8 pad0[0x260];
    u8 names[10][16];
    u8 pad360[0x168];
    s32 order[10];
} MpResultsMenu;

extern s32 mp_results_out_of_order(MpResultsMenu *arg0, s32 arg1, s32 arg2);
extern MatchResults match_results_short[];

/* Copies the ten player names into the results screen and, when there is a winning team, sorts
   the slot order for the scoreboard. */
void mp_results_sort(MpResultsMenu *menu) {
    s32 i;
    s32 j;

    for (i = 0; i < 10; i++) {
        if (match_results_short->player_names[i][0] != 0) {
            libc_strcpy((char *)menu->names[i], (char *)match_results_short->player_names[i]);
        } else {
            menu->names[i][0] = 0;
        }
        menu->order[i] = i;
    }
    if (match_results_short->winning_team != -1) {
        for (i = 0; i < 10; i++) {
            for (j = i + 1; j < 10; j++) {
                if (mp_results_out_of_order(menu, menu->order[i], menu->order[j])) {
                    s32 swap = menu->order[i];
                    menu->order[i] = menu->order[j];
                    menu->order[j] = swap;
                }
            }
        }
    }
}
