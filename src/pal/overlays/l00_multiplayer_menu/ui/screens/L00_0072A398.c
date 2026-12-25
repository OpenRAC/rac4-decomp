#include "common.h"
#include "pal/multiplayer_menu_items.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[0x24];
    void (*scale)(PalMenuItem *, f32, f32);
    u8 pad4C[8];
    void (*select)(PalMenuItem *, s32);
    u8 pad58[0x28];
    s32 (*setItems)(PalMenuItem *, s32, const char **);
    u8 pad84[0x1C];
    void (*enable)(PalMenuItem *, s32);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x1C];
    u8 pending;
    u8 pad261[0x10B];
    s32 selected;
} Screen;

typedef struct {
    u8 pad00[0xBD];
    u8 xBD;
} State;

extern State D_00171DB8;
extern u8 D_00220AD0, D_00220AD1;
extern char D_00220F88[];
extern void func_L00_0071BE28(s32, s32, u32);
extern void func_L00_0071FFC0(s32, f32, f32);
extern const char *func_0045E850(s32);
extern void *func_L00_0070A0C8(void *);
extern void *func_L00_0070A138(void *);

static inline void scale(PalMenuItem *item, f32 factor)
{
    ((Methods *)item->f58)->scale(item, factor, factor);
}

/* Set up the two member list filters and activate both owner items. */
void func_L00_0072A398(Screen *p)
{
    PalMultiplayerMenu *menu = &p->menu;
    func_L00_0071BE28((s32)menu, 0x2E, 0xFFFFFFFF);
    if (D_00171DB8.xBD == 4) {
        func_L00_0071FFC0(menu->f240 | 0x30, -0.01f, 0.0f);
    }
    func_L00_0071FD20(menu, 6, 1, 0x2B, 0x2A);
    func_L00_0071FD20(menu, 7, 2, 3, 0xFFFFFFFF);
    {
        const char *first[2] = {D_00220F88, func_0045E850(0x100F)};
        ((Methods *)menu->fB0[4]->f58)->setItems(menu->fB0[4], 2, first);
        menu->fB0[4]->f58->f20(menu->fB0[4], 3, 0);
        ((Methods *)menu->fB0[4]->f58)->enable(menu->fB0[4], 1);
        ((Methods *)menu->fB0[4]->f58)->select(menu->fB0[4], 0);
        if (D_00171DB8.xBD == 4) scale(menu->fB0[4], 0.9f);
        {
            const char *second[2] = {D_00220F88, func_0045E850(0x100C)};
            ((Methods *)menu->fB0[5]->f58)->setItems(menu->fB0[5], 2, second);
            menu->fB0[5]->f58->f20(menu->fB0[5], 3, 0);
            ((Methods *)menu->fB0[5]->f58)->enable(menu->fB0[5], 1);
            ((Methods *)menu->fB0[5]->f58)->select(menu->fB0[5], 0);
        }
    }
    func_L00_0071F230(menu);
    if (D_00171DB8.xBD == 5) scale(menu->fB0[11], 0.8f);
    menu->fB0[1]->f58->f20(menu->fB0[1], 1, 0);
    menu->fB0[0]->f58->f20(menu->fB0[0], 1, 0);
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070A0C8(menu->fB0[0]);
    func_L00_0070A138(menu->fB0[1]);
    p->pending = 1;
    p->selected = -1;
}
