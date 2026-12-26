#include "pal/multiplayer_menu_items.h"
#include "names/pal/levels.h"

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x270 - 0x244];
    s32 previous_selection;
    u8 pad274[0x6E4 - 0x274];
    s32 count;
} Screen;

extern s32 mp_menu_play_sound(s32);

/* Handles focus input for the buddy list in slot 12 of the main menu: inputs 3 and 4 move the
   focus to or from the list, and inputs 1 and 2 wrap the cursor at either end. Returns 1 when it
   consumed the input. */
s32 mp_main_menu_buddy_list_input(Screen *screen, s32 action)
{
    PalMenuItem **entries;
    u8 *entry_bytes;
    PalMenuItem **slot;
    PalMenuItem *entry;
    s32 index;
    s32 position;
    u32 selected;

    if ((u32)action - 3 < 2) {
        if (screen->base.f230 == 12) {
            mp_menu_play_sound(0x77);
            mp_screen_set_selection(&screen->base, screen->previous_selection, 0);
            entry = screen->base.fB0[12];
            entry->f58->f20(entry, 2, 0);
            return 1;
        }
        if (screen->count > 0) {
            mp_menu_play_sound(0x76);
            entry = screen->base.fB0[12];
            entry->f58->f20(entry, 4, 0);
            mp_screen_set_selection(&screen->base, 12, 0);
            return 1;
        }
    }

    if (screen->base.f230 != 12)
        goto unhandled;

    if (action == 1) {
        entry = screen->base.fB0[12];
        entries = screen->base.fB0;
        if (palMenuListMethods(entry)->getValue(entry) == 0) {
            mp_menu_play_sound(0x79);
            selected = screen->base.f230;
            index = screen->count;
            slot = entries + selected;
            --index;
            goto select;
        }
    }
    if (action != 2)
        goto unhandled;
    entries = screen->base.fB0;
    entry_bytes = (u8 *)&screen->base.fB0;
    entry = *(PalMenuItem **)(entry_bytes + ((u32)screen->base.f230 << 2));
    position = palMenuListMethods(entry)->getValue(entry);
    entry = *(PalMenuItem **)(entry_bytes + ((u32)screen->base.f230 << 2));
    if (position != palMenuListMethods(entry)->getCount(entry) - 1)
        goto unhandled;
    mp_menu_play_sound(0x79);
    selected = screen->base.f230;
    index = 0;
    slot = entries + selected;
select:
    entry = *slot;
    palMenuListMethods(entry)->setValue(entry, index);
    return 1;
unhandled:
    return 0;
}
