#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 pad0;
    s32 state;
} MpScreenItem;
typedef struct {
    u8 pad0[0xB0];
    MpScreenItem *items[(0x230 - 0xB0) / 4];
    s32 focused_item;
} MpScreen;
s32 mp_screen_first_selectable(MpScreen *); /* extern */
s32 mp_screen_next_selectable(MpScreen *, s32); /* extern */
s32 mp_screen_set_selection(MpScreen *, s32, s32); /* extern */
/* Keeps the selection valid: picks the first or next selectable widget when the current one is
   missing or unselectable, and re-selects one in state 4. Returns the previous slot. */
s32 mp_screen_validate_selection(MpScreen *screen) {
    s32 slot;
    s32 state;
    s32 var_v0;
    slot = screen->focused_item;
    if (slot == -1) {
        var_v0 = mp_screen_first_selectable(screen);
        goto block_4;
    }
    state = screen->items[slot]->state;
    if (state < 4) {
        var_v0 = mp_screen_next_selectable(screen, -1);
block_4:
        mp_screen_set_selection(screen, var_v0, 0);
        return slot;
    }
    if (state < 5) mp_screen_set_selection(screen, slot, 0);
    return slot;
}
