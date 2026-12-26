#include "common.h"
#include "names/levels.h"

// Index of the first entry of the +0xB0 list (count +0xAC) whose +0x4 is at least 4, or -1.

typedef struct MpScreenItem {
    char _p0[0x4];
    s32 state;
} MpScreenItem;

typedef struct MpScreen {
    char _p0[0xAC];
    s32 item_count;
    MpScreenItem *items[1];
    char _pB4[0x230 - 0xB4];
    s32 focused_item;
} MpScreen;

/* Returns the index of the first selectable widget (state at least 4), or -1. */
s32 mp_screen_first_selectable(MpScreen *screen) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < screen->item_count; i++) {
        if (screen->items[i]->state >= 4) {
            result = i;
            break;
        }
    }
    return result;
}
