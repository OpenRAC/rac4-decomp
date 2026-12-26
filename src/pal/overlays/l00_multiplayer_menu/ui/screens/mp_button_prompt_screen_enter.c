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

extern const Table mp_button_prompt_button_table;
extern s32 mp_menu_play_sound(s32);
extern void mp_screen_push_layer(u8 *);
extern s32 gui_element_set_text_level(s32, u32);

/* Set the screen's menu resources and enable both dependent widgets. */
void mp_button_prompt_screen_enter(Menu *menu)
{
    struct Context *context;
    PalMenuItem *widget;
    u32 i;
    Table table;

    if (!menu->flag) {
        mp_menu_play_sound(7);
    }
    context = mp_menu_manager;
    ((u8 *)context)[0x114] = 1;
    mp_screen_push_layer((u8 *)&menu->base);
    table = mp_button_prompt_button_table;

    for (i = 0; i < 10; ++i) {
        gui_element_set_text_level(menu->base.f240 | table.entries[i].mask, table.entries[i].value);
    }
    widget = menu->base.fB0[0];
    widget->f58->f20(widget, 2, 0);
    widget = menu->base.fB0[1];
    widget->f58->f20(widget, 2, 0);
    mp_screen_start_widgets(&menu->base);
}
