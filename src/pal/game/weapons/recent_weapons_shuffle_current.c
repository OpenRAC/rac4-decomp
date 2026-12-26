#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct { char _p0[0x98]; s32 flags; char tail[0x1C]; } QuickSelectState;
extern s32 recent_weapons[][3];
extern s32 D_00222110[2];
extern QuickSelectState quick_select_pal[];
extern s32 gui_context_current_pal(void);
extern void copy_aligned(void *, void *, s32);
extern s32 int_wrap_range_pal(void *, s32, s32, s32);

/* Shuffles the first n words of the current player's row by random picks, then flags the other player's record. */
void recent_weapons_shuffle_current(s32 n, s32 seed) {
    s32 buf[4];
    s32 i;
    s32 idx;

    i = 0;
    idx = gui_context_current_pal();
    copy_aligned(buf, recent_weapons[idx], n << 2);
    for (; i < n; i++) {
        recent_weapons[idx][i] = buf[int_wrap_range_pal(D_00222110, i + seed, 0, n - 1)];
    }
    quick_select_pal[idx == 0].flags |= 1;
}
