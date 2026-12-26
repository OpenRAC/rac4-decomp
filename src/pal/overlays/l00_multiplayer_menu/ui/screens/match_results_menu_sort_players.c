#include "pal/l00_roster_001E0DF8.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct List {
    u8 pad0[0x260];
    char names[10][16];
    s32 ids[10];
    s32 order[10];
} List;

extern char *libc_strcpy(char *, u8 *);
extern s32 match_results_menu_sorts_after(List *, s32, s32);

static inline Roster *roster(void) {
    return &match_results;
}

/* Copies the ten player names and ids into the screen, with -1 for empty slots, then sorts the
   slot order for the results table. */
void match_results_menu_sort_players(List *l) {
    s32 i;
    s32 j;
    s32 swap;
    u8 *name;

    for (i = 0; i < 10; i++) {
        name = roster()->names[i];
        if (*name != 0) {
            l->ids[i] = roster()->ids[i];
            libc_strcpy(l->names[i], name);
        } else {
            l->ids[i] = -1;
            l->names[i][0] = 0;
        }
        l->order[i] = i;
    }
    for (i = 0; i < 10; i++) {
        for (j = i + 1; j < 10; j++) {
            if (match_results_menu_sorts_after(l, l->order[i], l->order[j]) != 0) {
                swap = l->order[i];
                l->order[i] = l->order[j];
                l->order[j] = swap;
            }
        }
    }
}
