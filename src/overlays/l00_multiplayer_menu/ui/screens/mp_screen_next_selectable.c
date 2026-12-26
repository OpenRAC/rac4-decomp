#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 state;
} MpScreenItem;

typedef struct {
    u8 pad0[0xAC];
    s32 item_count;
    MpScreenItem *items[96];
    s32 focused_item;
} MpScreen;

/* Returns the next selectable widget after `from` (the current selection when -1), wrapping
   around, or -1. */
s32 mp_screen_next_selectable(MpScreen *screen, s32 from) {
    s32 result = -1;
    s32 i;
    s32 k;
    s32 slot;

    if (from == -1) {
        from = screen->focused_item;
    }
    for (i = 0; i < screen->item_count; i++) {
        k = i + 1;
        slot = (from + k) % screen->item_count;
        if (screen->items[slot]->state >= 4) {
            result = slot;
            break;
        }
    }
    return result;
}
