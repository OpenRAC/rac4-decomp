/* PAL donor: src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_players_menu_enter.c at 644415c01fe78ac8dadef4f519cb3e5bfe433537. */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct MpWidget {
    u8 pad00[0x58];
    void *methods;
} MpWidget;

typedef struct {
    u8 pad00[0xB0];
    MpWidget *widgets[(0x240 - 0xB0) / 4];
    s32 gui_id_base;
} PlayersMenu;

typedef struct {
    u8 pad00[0x20];
    s32 (*setState)(MpWidget *, s32, s32);
    u8 pad24[0x80 - 0x24];
    s32 (*setItems)(MpWidget *, s32, const char **);
    u8 pad84[0x1C];
    void (*enable)(MpWidget *, s32);
    u8 padA4[0x40];
    void (*clear)(MpWidget *);
    u8 padE8[0x120 - 0xE8];
    f32 (*width)(MpWidget *);
} Methods;

typedef struct {
    PlayersMenu menu;
    u8 pad244[0x1C];
    s32 count, index, selected;
} Screen;

extern u8 mp_message_deferred_dispatch_enabled, mp_message_prompt_dispatch_enabled;
typedef struct {
    s32 id;
    u8 pad04[4];
    char name[16];
} Entry;

extern Entry mp_listed_players[];
extern char D_L00_004EC590[][64], mp_players_menu_names[][64];
extern void text_from_utf8_n_mp(s32, s32, s32);
extern f32 gui_element_get_width_level(s32);
extern s32 gui_element_set_visible(s32, s32);
extern void text_copy_truncated(char *, const char *, s32, f32, f32, f32);
extern void mp_screen_setup_frame(s32, s32, u32);
extern void mp_screen_set_image(PlayersMenu *, s32, s32, s32, s32);
extern void mp_screen_start_widgets(PlayersMenu *);
extern void *mp_unread_message_icon_set(void *);
extern void *mp_unread_message_label_set(void *);

/* Populate the list from the eleven stored profiles and fit each displayed name. */
void mp_players_menu_enter(Screen *p) {
    PlayersMenu *menu = &p->menu;
    s32 i;

    mp_screen_setup_frame((s32)menu, 0x36, 0xFFFFFFFF);
    mp_screen_set_image(menu, 2, 1, 0x32, 0x33);
    mp_screen_set_image(menu, 3, 2, 3, 4);
    gui_element_set_visible(menu->gui_id_base | 0x23, 0);
    gui_element_set_visible(menu->gui_id_base | 0x24, 0);
    gui_element_set_visible(menu->gui_id_base | 0x22, 0);
    gui_element_set_visible(menu->gui_id_base | 0x51, 0);
    ((Methods *)menu->widgets[2]->methods)->setState(menu->widgets[2], 1, 0);
    mp_screen_start_widgets(menu);
    for (i = 0; i < 11; i++) {
        ((Methods *)menu->widgets[8 + i]->methods)->clear(menu->widgets[8 + i]);
    }
    ((Methods *)menu->widgets[20]->methods)->setState(menu->widgets[20], 1, 0);
    p->index = -1;
    p->selected = -1;
    p->count = 0;
    {
        s32 capacity = 11;
        const char *names[capacity];
        Entry *entry;
        s32 k;
        for (k = capacity - 1; k >= 0; k--) {
            names[k] = D_L00_004EC590[k];
        }
        for (k = 0; k < 11; k++) {
            entry = &mp_listed_players[k];
            if (entry->id >= 0) {
                f32 f;
                char *src, *dst;
                text_from_utf8_n_mp((s32)mp_players_menu_names[p->count], (s32)entry->name, 16);
                dst = D_L00_004EC590[p->count];
                src = mp_players_menu_names[p->count];
                f = ((Methods *)menu->widgets[4]->methods)->width(menu->widgets[4]);
                text_copy_truncated(dst, src, 0, f, gui_element_get_width_level(menu->gui_id_base | 0x2F), 0.95f);
                p->count++;
            }
        }
        ((Methods *)menu->widgets[4]->methods)->setItems(menu->widgets[4], p->count, names);
        {
            s32 state = p->count > 0 ? 4 : 2;
            ((Methods *)menu->widgets[4]->methods)->setState(menu->widgets[4], state, 0);
        }
        ((Methods *)menu->widgets[4]->methods)->enable(menu->widgets[4], 1);
        ((Methods *)menu->widgets[1]->methods)->setState(menu->widgets[1], 1, 0);
        ((Methods *)menu->widgets[0]->methods)->setState(menu->widgets[0], 1, 0);
        mp_message_deferred_dispatch_enabled = 1;
        mp_message_prompt_dispatch_enabled = 1;
        mp_unread_message_icon_set(menu->widgets[0]);
        mp_unread_message_label_set(menu->widgets[1]);
    }
}
