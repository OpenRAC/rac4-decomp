/* cflags: -fno-strength-reduce */
/* PAL SCES_532.85 near draft.
 * SIZE ours 340 / disc 336.
 * The clamp restores the retail copy/movz sequence and register choice. The loop retains an
 * extra test and different cursor lifetimes. Requires an initialized menu with the advertised
 * row bounds. PAL forwards a float to the widget provider while its canonical C declaration
 * still omits it.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0074E088 nonmatching/pal/l00_multiplayer_menu/func_L00_0074E088.c --diff
 */
#include "pal/multiplayer_menu_items.h"

extern void func_L00_00764E68(s32, s32, s32, PalMenuItem *, f32);

typedef struct {
    PalMenuItemMethods base;
    void (*f24)(PalMenuItem *, s32, s32);
} RowMethods;

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x1C];
    s32 words[0x100];
    s32 count;
    s32 start;
    s32 selection;
} Menu;
// Clamp the visible row and refresh six menu slots from the list at +0x260.
void func_L00_0074E088(Menu *menu, s32 arg1) {
    s32 count;
    s32 last;
    s32 v;
    s32 i;
    PalMenuItem **widgets;
    s32 *words;

    count = menu->count;
    last = count - 1;
    v = (arg1 <= last) ? arg1 : last;
    if (!(-1 < v)) {
        v = 0;
    }
    menu->selection = v;
    menu->start = v;
    if (!(v + 5 < count)) {
        s32 w;

        w = count - 6;
        if (last < w) {
            w = last;
        }
        if (!(-1 < w)) {
            w = 0;
        }
        menu->start = w;
    }
    widgets = menu->base.fB0;
    words = menu->words;
    i = 0;
    do {
        s32 base;
        s32 idx;

        base = menu->start;
        idx = i + base;
        if (idx < menu->count) {
            PalMenuItem **slot = &widgets[i + 1];
            func_L00_00764E68(words[idx], 0, menu->base.f240 | 0x14, *slot, 1.0f);
            ((RowMethods *)(*slot)->f58)->f24(*slot, 4, 0);
            ++i;
        } else {
            ++i;
            ((RowMethods *)widgets[i]->f58)->f24(widgets[i], 1, 0);
        }
    } while (i < 6);
    func_L00_0071F750(&menu->base, menu->selection - menu->start + 1, 0);
}
