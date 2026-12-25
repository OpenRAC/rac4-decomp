#include "common.h"
#include "pal/multiplayer_menu_items.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    PalMultiplayerMenu base;
    u8 pad244[0x25];
    u8 flag;
} Menu;

typedef struct {
    s32 mask;
    u32 value;
} TableEntry;

typedef struct {
    TableEntry entries[10];
} Table;

extern const Table D_L00_004BB9F8;
extern s32 func_L00_007697C0(s32);
extern void func_L00_0071BAF8(u8 *);
extern s32 gui_element_set_text_level(s32, u32);

/* Set the screen's menu resources and enable both dependent widgets. */
void func_L00_0072DE10(Menu *menu)
{
    struct Context *context;
    PalMenuItem *widget;
    u32 i;
    Table table;

    if (!menu->flag) {
        func_L00_007697C0(7);
    }
    context = mp_menu_manager;
    ((u8 *)context)[0x114] = 1;
    func_L00_0071BAF8((u8 *)&menu->base);
    table = D_L00_004BB9F8;

    for (i = 0; i < 10; ++i) {
        gui_element_set_text_level(menu->base.f240 | table.entries[i].mask, table.entries[i].value);
    }
    widget = menu->base.fB0[0];
    widget->f58->f20(widget, 2, 0);
    widget = menu->base.fB0[1];
    widget->f58->f20(widget, 2, 0);
    func_L00_0071F230(&menu->base);
}
