#include "common.h"
#include "names/levels.h"

typedef struct Widget Widget;

typedef struct {
    u8 pad0[0x64];
    void (*set_color)(Widget *, u32);
} WidgetMethods;

struct Widget {
    u8 pad0[0x58];
    WidgetMethods *vtable;
};

typedef struct {
    u8 pad0[0xC4];
    Widget *weapon_icons[8];
    u8 padE4[0x2EC - 0xE4];
    u8 option_flags[8];
} GameDetailsMenu;

extern s32 mp_eight_toggle_screen_option_count(void);
extern s32 mp_eight_toggle_screen_flag_index(s32);

/* Colours every item of the menu by whether its option is on. */
void game_details_menu_color_weapon_items(GameDetailsMenu *menu) {
    s32 i;

    for (i = 0; i < mp_eight_toggle_screen_option_count(); i++) {
        Widget **item = &menu->weapon_icons[i];

        (*item)->vtable->set_color(*item, menu->option_flags[mp_eight_toggle_screen_flag_index(i)] ? 0x70B6AB9E : 0x80404040);
    }
}
