/* SCES_532.85 near miss.
 * SIZE 484/488. The prologue, indexed state loop and final selection are scheduled differently.
 * The canonical call types are retained. The PAL callees were verified
 * independently. The positional audit sees shifted call lanes.
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L00_007675A8 nonmatching/pal/l00_multiplayer_menu/func_L00_007675A8.c --diff
 */
#ifndef PAL_MULTIPLAYER_MENU_ITEMS_H
#define PAL_MULTIPLAYER_MENU_ITEMS_H

#include "pal/multiplayer_menu.h"

typedef struct PalMenuItem PalMenuItem;

typedef struct {
    u8 pad00[0x10];
    void (*f10)(PalMenuItem *);
    u8 pad14[8];
    void (*f1C)(PalMenuItem *);
    void (*f20)(PalMenuItem *, s32, s32);
    u8 pad24[0x40];
    void (*f64)(PalMenuItem *, u32);
    u8 pad68[0x80];
    s32 (*fE8)(PalMenuItem *, const void *);
} PalMenuItemMethods;

struct PalMenuItem {
    u8 pad00[4];
    s32 f4;
    u8 pad08[0x50];
    PalMenuItemMethods *f58;
};

struct Type1 {
    u8 pad00[0xC];
    PalMenuItem *fC;
    u8 pad10[0xAC - 0x10];
    s32 fAC;
    PalMenuItem *fB0[(0x230 - 0xB0) / 4];
    s32 f230;
    u8 pad234[4];
    u32 f238;
    s32 f23C;
    s32 f240;
};

void func_L00_0071F230(PalMultiplayerMenu *menu);
s32 func_L00_0071F750(PalMultiplayerMenu *menu, s32 index, s32 reason);

#endif

extern void func_L00_0071BAF8(u8 *menu);
extern void func_L00_0071BB90(void *menu, u32 item, s32 value);
extern s32 func_L00_0069F6B8(s32 handle, f32 x, f32 y);

static inline void set_item_mode(PalMenuItem *item, s32 mode)
{
    item->f58->f20(item, mode, 0);
}

static inline void set_item_color(PalMenuItem *item, u32 color)
{
    item->f58->f64(item, color);
}

extern s32 func_L00_00764DD8(s32 index);
extern s32 func_L00_0071B768(PalMultiplayerMenu *menu);

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x1C];
    s32 f260[4];
    s32 f270;
    u8 f274;
} MenuFourEntries;

/* Open the four-entry menu and select its first enabled entry. */
void func_L00_007675A8(MenuFourEntries *menu)
{
    PalMultiplayerMenu *base = &menu->base;
    PalMenuItem **items = base->fB0;
    s32 *states = menu->f260;
    PalMenuItemMethods *methods;
    const void *label;
    s32 i;

    menu->f274 = 0;
    func_L00_0071BAF8((u8 *)base);
    func_L00_0071BB90(base, 0x11, -1);
    func_L00_0069F6B8(base->f240, 0.0f, 0.0f);
    set_item_mode(base->fB0[1], 4);
    set_item_mode(base->fB0[2], 4);
    set_item_mode(base->fB0[3], 4);
    set_item_mode(base->fB0[4], 4);
    func_L00_0071F230(base);
    methods = base->fB0[0]->f58;
    label = (const void *)func_L00_00764DD8(0);
    methods->fE8(base->fB0[0], label);

    i = 0;
    do {
        s32 next;
        s32 state = states[i];

        next = i + 1;
        if (state == -1) {
            PalMenuItem **slot = &items[next];
            set_item_mode(*slot, 3);
            set_item_color(*slot, 0x80404040U);
        } else {
            if (state != 0) {
                i++;
                set_item_color(items[i], 0x70B6AB9EU);
            } else {
                i++;
                set_item_color(items[i], 0x80404040U);
            }
            continue;
        }
        i = next;
    } while (i < 4);

    func_L00_0071F750(base, func_L00_0071B768(base), 0);
    menu->f270 = base->f230 - 1;
}
