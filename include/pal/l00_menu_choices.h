#ifndef RAC4_PAL_L00_MENU_CHOICES_H
#define RAC4_PAL_L00_MENU_CHOICES_H

#include "pal/multiplayer_menu_items.h"
#include "ee_color.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x64 - 0x24];
    void (*setColor)(PalMenuItem *, u32);
    u8 pad68[0xE8 - 0x68];
    void (*fE8)(PalMenuItem *, s32);
} PalMenuChoiceMethods;

static inline PalMenuChoiceMethods *palMenuChoiceMethods(PalMenuItem *item) {
    return (PalMenuChoiceMethods *)item->f58;
}

void func_L00_0071BAF8(u8 *menu);
void func_L00_0071BB90(void *menu, u32 count, u32 mask);
s32 func_L00_0069F6B8(s32 handle, f32 x, f32 y);

static inline void palMenuInitChoices(PalMultiplayerMenu *menu, u32 count) {
    func_L00_0071BAF8((u8 *)menu);
    func_L00_0071BB90(menu, count, 0xFFFFFFFFu);
    func_L00_0069F6B8(menu->f240, 0.0f, 0.0f);
    menu->fB0[1]->f58->f20(menu->fB0[1], 4, 0);
    menu->fB0[2]->f58->f20(menu->fB0[2], 4, 0);
    menu->fB0[3]->f58->f20(menu->fB0[3], 4, 0);
    menu->fB0[4]->f58->f20(menu->fB0[4], 4, 0);
}

#endif
