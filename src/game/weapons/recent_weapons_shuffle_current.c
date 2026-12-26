#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x98];
    s32 flags;
    u8 tail[0x1C];
} QuickSelectState;

extern void copy_aligned(void *, const void *, s32);
extern s32 int_wrap_range(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 gui_context_current(void);

extern s32 recent_weapons_short[][3];
extern s32 D_222010;
extern QuickSelectState quick_select_short[];

/* Copies and shuffles the current context's 3-entry table and marks the opposite context's flag bit 0. */
void recent_weapons_shuffle_current(s32 count, s32 seed) {
    s32 values[3];
    s32 index = gui_context_current();
    s32 *p = recent_weapons_short[index];
    s32 i;

    copy_aligned(values, p, count * 4);
    for (i = 0; i < count; i++) {
        p[i] = values[int_wrap_range(&D_222010, i + seed, 0, count - 1)];
    }
    quick_select_short[index == 0 ? 1 : 0].flags |= 1;
}
