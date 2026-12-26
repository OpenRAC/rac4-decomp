#include "pal/l00_roster_001E0DF8.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct List {
    u8 pad0[0x260];
    char names[10][16];
    u8 pad300[0x168];
    s32 order[10];
} List;

extern char *libc_strcpy(char *, u8 *);
extern s32 mp_results_out_of_order(List *, s32, s32);

static inline Roster *roster(void) {
    return &match_results;
}

// roster sort
void mp_results_sort(List *l) {
    s32 i;
    s32 j;
    s32 t;
    u8 *src;

    for (i = 0; i < 10; i++) {
        src = roster()->names[i];
        if (*src != 0) {
            libc_strcpy(l->names[i], src);
        } else {
            l->names[i][0] = 0;
        }
        l->order[i] = i;
    }
    if (roster()->x1C != -1) {
        for (i = 0; i < 10; i++) {
            for (j = i + 1; j < 10; j++) {
                if (mp_results_out_of_order(l, l->order[i], l->order[j]) != 0) {
                    t = l->order[i];
                    l->order[i] = l->order[j];
                    l->order[j] = t;
                }
            }
        }
    }
}
