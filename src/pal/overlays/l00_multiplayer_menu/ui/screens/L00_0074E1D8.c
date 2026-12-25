#include "common.h"
#include "pal/multiplayer_menu_items.h"

typedef struct {
    PalMenuItemMethods base;
    void (*f24)(PalMenuItem *, s32, s32);
} ItemMethods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x260 - 0x244];
    s32 entries[256];
    s32 count;
    s32 first;
    s32 selected;
} MpListPopup;

/* The PAL menu wrapper passes the scale in f12 through to func_L00_00764EA8. */
extern void func_L00_00764E68(s32, s32, s32, PalMenuItem *, f32);
extern s32 func_L00_007697C0(s32);

static inline void refresh(MpListPopup *list)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (i + list->first < list->count) {
            func_L00_00764E68(list->entries[i + list->first], 0, list->menu.f240 | 0x14, list->menu.fB0[i + 1], 1.0f);
            ((ItemMethods *)list->menu.fB0[i + 1]->f58)->f24(list->menu.fB0[i + 1], 4, 0);
        } else {
            ((ItemMethods *)list->menu.fB0[i + 1]->f58)->f24(list->menu.fB0[i + 1], 1, 0);
        }
    }
}

/* Moves the list popup's selection by the given step with wraparound, scrolls the six visible
   rows when needed and plays a sound. */
void func_L00_0074E1D8(MpListPopup *list, s32 step)
{
    list->selected += step;
    if (list->selected < 0) {
        list->selected += list->count;
    } else if (list->selected >= list->count) {
        list->selected -= list->count;
    }

    if (list->selected < list->first) {
        list->first = list->selected;
        refresh(list);
    } else if (list->selected >= list->first + 6) {
        list->first = list->selected - 5;
        refresh(list);
    }
    func_L00_0071F750(&list->menu, list->selected - list->first + 1, 0);
    func_L00_007697C0(0xBD);
}
