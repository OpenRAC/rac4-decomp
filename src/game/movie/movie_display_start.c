#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 sce_gs_sync_v(s32);
extern s32 progressive_scan;
extern s32 D_00221EF0;
extern s32 D_00221EF4;

typedef struct { s32 a, b; } Pair;

/* Waits until `sce_gs_sync_v` no longer returns arg0 or `progressive_scan` becomes set, then sets
 * D_00221EF0 to 1 and clears D_00221EF4. */

/* FAKEMATCH: the self-assignment
 * *(Pair *)&D_00221EF0 = *(Pair *)&D_00221EF0 copies the two globals onto themselves and does
 * nothing at runtime, and the empty do { } while (0) emits nothing either. Together they
 * make the compiler schedule the D_00221EF0 store before the ld of $ra. Neither works alone
 * (each leaves the same 3 words), and no plain wording found so far gives retail's order. */
void movie_display_start(s32 arg0)
{
    s32 one = 1;
    while (sce_gs_sync_v(0) == arg0 && progressive_scan == 0) {
    }
    *(Pair *)&D_00221EF0 = *(Pair *)&D_00221EF0;
    do {
    } while (0);
    D_00221EF0 = one;
    D_00221EF4 = 0;
}
