#include "pal/l00_roster_001E0DF8.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct List {
    u8 pad0[0x260];
    char names[10][16];
} List;

extern u8 *D_L00_0021E070;
extern s32 libc_strlen(char *);

static inline Roster *roster(void) {
    return &match_results;
}

/* Sort comparison for two player slots: returns 1 when slot a belongs after slot b. Empty names
   go last, then absent slots, then players off the preferred team; the rest go by descending
   score, ties by the lower second value. */
s32 match_results_menu_sorts_after(List *l, s32 a, s32 b) {
    Roster *r;
    u8 *q;
    s32 *t;
    s32 *sc;
    s16 *k;

    if (libc_strlen(l->names[a]) == 0 && libc_strlen(l->names[b]) == 0) {
        return 0;
    }
    if (libc_strlen(l->names[a]) == 0) {
        return 1;
    }
    if (libc_strlen(l->names[b]) == 0) {
        return 0;
    }
    if (D_L00_0021E070 != NULL) {
        q = D_L00_0021E070 + 0x104;
        if (q[a] == 0xFF) {
            return 1;
        }
        if (q[b] == 0xFF) {
            return 0;
        }
    }
    r = roster();
    if (r->x18 != 0 && r->x1C != -1) {
        t = r->team;
        if (t[a] != r->x1C) {
            if (t[b] == r->x1C) {
                return 1;
            }
        } else if (t[b] != r->x1C) {
            return 0;
        }
    }
    r = roster();
    sc = r->score;
    if (sc[a] < sc[b]) {
        return 1;
    }
    if (sc[a] == sc[b]) {
        k = r->kills;
        if (k[a] > k[b]) {
            return 1;
        }
    }
    return 0;
}
