#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct MenuWidget MenuWidget;
typedef struct {
    u8 pad0[0x20];
    s32 (*set_state)(MenuWidget *, s32, s32);
    void (*set_state4)(MenuWidget *, s32, s32);
    void (*set_label)(MenuWidget *, u8 *);
    u8 pad2C[0x48 - 0x2C];
    void (*set_scale)(MenuWidget *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(MenuWidget *, s32);
} MenuWidgetVtable;
struct MenuWidget {
    u8 pad0[0x58];
    MenuWidgetVtable *x58;
};

typedef struct {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB4 - 0xA4];
    MenuWidget *xB4;
    MenuWidget *xB8;
    MenuWidget *xBC;
    MenuWidget *xC0;
    MenuWidget *xC4;
    MenuWidget *xC8;
    MenuWidget *xCC;
    MenuWidget *xD0;
    MenuWidget *xD4;
    u8 padD8[0x240 - 0xD8];
    s32 gui_id_base;
    u8 pad244[0x260 - 0x244];
    s32 state;
} NetSetupMenu;

extern u8 game_settings[];
u8 net_setup_menu_first_open = 0;
f32 net_setup_menu_label_x = 0;
f32 net_setup_menu_label_y = 0;

extern void mp_screen_setup_frame_pal(NetSetupMenu *, s32, u32);
extern void mp_screen_start_widgets(NetSetupMenu *);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern u8 *text_get(s32);
extern s32 gui_element_set_text_level_pal(s32, u8 *);
extern s32 gui_element_set_position_mp_menu(s32, f32, f32);
extern s32 gui_element_get_position_level_pal(s32, f32 *, f32 *);
extern void mp_net_status_tables_set(s32);

/* Opens the network setup screen: sets the widget states and texts, scales some of them when the
   byte at `game_settings`+0xBD is 4, and starts the state machine at state 1. */
void net_setup_menu_open(NetSetupMenu *menu) {
    mp_screen_setup_frame_pal(menu, 0x18, 0xFFFFFFFF);
    menu->xC8->x58->set_state(menu->xC8, 2, 0);
    menu->xB4->x58->set_state(menu->xB4, 2, 0);
    menu->xB8->x58->set_state(menu->xB8, 2, 0);
    menu->xBC->x58->set_state(menu->xBC, 2, 0);
    menu->xC0->x58->set_state(menu->xC0, 2, 0);
    {
        f32 scale = 0.8f;
        menu->xC4->x58->set_scale(menu->xC4, scale, scale);
    }
    menu->xC4->x58->x54(menu->xC4, 0);
    menu->xC4->x58->set_state(menu->xC4, 2, 0);
    menu->xD4->x58->x54(menu->xD4, 0);
    menu->xD4->x58->set_state(menu->xD4, 2, 0);
    menu->xD0->x58->x54(menu->xD0, 0);
    menu->xD0->x58->set_state(menu->xD0, 2, 0);
    menu->xCC->x58->x54(menu->xCC, 0);
    menu->xCC->x58->set_state(menu->xCC, 2, 0);
    switch (game_settings[0xBD]) {
    case 4: {
        f32 scale;
        if (net_setup_menu_first_open != 0) {
            net_setup_menu_first_open = 0;
            gui_element_get_position_level_pal(menu->gui_id_base | 0x1B, &net_setup_menu_label_x, &net_setup_menu_label_y);
            net_setup_menu_label_x += 0.03f;
        }
        gui_element_set_position_mp_menu(menu->gui_id_base | 0x1B, net_setup_menu_label_x, net_setup_menu_label_y);
        scale = 0.9f;
        menu->xC8->x58->set_scale(menu->xC8, scale, scale);
        menu->xCC->x58->set_scale(menu->xCC, scale, scale);
        menu->xD0->x58->set_scale(menu->xD0, scale, scale);
        menu->xD4->x58->set_scale(menu->xD4, scale, scale);
            break;
    }
    case 3: {
        f32 scale = 0.9f;
        menu->xD0->x58->set_scale(menu->xD0, scale, scale);
        menu->xD4->x58->set_scale(menu->xD4, scale, scale);
            break;
    }
    }
    gui_element_set_visible(menu->gui_id_base | 0x2B, 0);
    gui_element_set_visible(menu->gui_id_base | 0x2A, 0);
    gui_element_set_visible(menu->gui_id_base | 0x28, 0);
    gui_element_set_visible(menu->gui_id_base | 0x27, 0);
    gui_element_set_visible(menu->gui_id_base | 0x26, 0);
    gui_element_set_text_level_pal(menu->gui_id_base | 0x23, text_get(0x2EAC));
    gui_element_set_text_level_pal(menu->gui_id_base | 0x1E, text_get(0x2EAB));
    gui_element_set_visible(menu->gui_id_base | 0x24, 0);
    gui_element_set_visible(menu->gui_id_base | 0x11, 1);
    mp_screen_set_image(menu, 0x20, 1, 0x16, 0x17);
    mp_screen_start_widgets(menu);
    mp_net_status_tables_set(game_settings[0xBD]);
    menu->state = 1;
    menu->xA0 = 0x1A;
    menu->xB4->x58->set_label(menu->xB4, text_get(0x2EB0));
    menu->xB4->x58->set_state4(menu->xB4, 3, 0);
    menu->xB8->x58->set_label(menu->xB8, text_get(0x2EB0));
    menu->xB8->x58->set_state4(menu->xB8, 3, 0);
    menu->xBC->x58->set_label(menu->xBC, text_get(0x2EB0));
    menu->xBC->x58->set_state4(menu->xBC, 3, 0);
    menu->xC0->x58->set_label(menu->xC0, text_get(0x2EB0));
    menu->xC0->x58->set_state4(menu->xC0, 3, 0);
}
