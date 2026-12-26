#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct VObj VObj;

typedef struct ListWidgetVtable {
    u8 pad0[0x20];
    void (*set_state)(VObj *, s32, s32);
    u8 pad24[0x44 - 0x24];
    s32 (*get_hint)(VObj *);
    u8 pad48[0x7C - 0x48];
    void (*x7C)(VObj *);
    void (*set_options)(VObj *, s32, const char **);
    u8 pad84[0x88 - 0x84];
    void (*set_scroll)(VObj *, s32);
    s32 (*x8C)(VObj *);
    s32 (*get_scroll)(VObj *);
    s32 (*get_count)(VObj *);
    u8 pad98[0xA4 - 0x98];
    void (*set_selected)(VObj *, s32);
    s32 (*get_selected)(VObj *);
    u8 padAC[0xE8 - 0xAC];
    void (*set_text)(VObj *, const char *);
    u8 padEC[0x110 - 0xEC];
    void (*set_image)(VObj *, s32);
} ListWidgetVtable;

struct VObj {
    u8 pad0[0x58];
    ListWidgetVtable *vt;
};

typedef struct GameListMenu {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB0 - 0xA4];
    VObj *widgets[(0x230 - 0xB0) / 4];
    s32 focused_item;
    u8 pad234[0x240 - 0x234];
    s32 gui_id_base;
    u8 pad244[0x260 - 0x244];
    u8 x260[0x6C5 - 0x260];
    u8 x6C5;
    u8 x6C6;
    u8 pad6C7[0x6D0 - 0x6C7];
    s32 game_ids[(0x9C8 - 0x6D0) / 4];
    s32 x9C8[(0xCC0 - 0x9C8) / 4];
    s32 map_levels[(0xFB8 - 0xCC0) / 4];
    s32 xFB8[(0x12B0 - 0xFB8) / 4];
    s32 x12B0[1];
} GameListMenu;

typedef struct {
    u8 pad0[0x260];
    s32 game_id;
    s32 x264;
    s32 x268;
} GameJoinScreen;

typedef struct MpMenuManagerView {
    u8 pad0[0xA4];
    GameJoinScreen *xA4;
    u8 padA8[0x118 - 0xA8];
    s32 next_screen;
} MpMenuManagerView;

typedef struct {
    u8 pad0[0x263];
    u8 f263;
} Session;

typedef struct {
    const char *text[5];
} Names;

extern Session online_session_state;
extern MpMenuManagerView *mp_menu_manager;
extern char game_list_blank_text[];

extern void game_list_menu_refresh(GameListMenu *);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern void mp_menu_play_sound(s32);
extern void mp_screen_set_selection(GameListMenu *, s32, s32);
extern s32 mp_screen_input_selected_widget(GameListMenu *, s32);
extern void game_filter_menu_apply_filter(GameListMenu *);
extern s32 mp_game_join_with_dialogs(s32, s32, s32, s32);
extern const char *text_get(s32);
extern void mp_game_list_sync_filters(void *);
extern const char *mp_map_name_for_level(s32);
extern void mp_screen_set_hint(GameListMenu *, u32);

/* Tells a screen which game it shows. */
static __inline__ void open_game(GameJoinScreen *screen, s32 game, s32 other, s32 kind) {
    screen->game_id = game;
    screen->x264 = other;
    screen->x268 = kind;
}

/* Input of the game list screen: moves between the filters, the list and the buttons, joins or opens the chosen game and shows its details. */
s32 game_list_menu_update(GameListMenu *menu, s32 input) {
    MpMenuManagerView *menu_state = mp_menu_manager;
    s32 a, b, c, id;
    s32 result;
    s32 row;

    game_list_menu_refresh(menu);
    a = menu->widgets[10]->vt->get_scroll(menu->widgets[10]);
    b = menu->widgets[10]->vt->x8C(menu->widgets[10]);
    c = menu->widgets[10]->vt->get_count(menu->widgets[10]);
    id = menu->gui_id_base;
    mp_menu_scrollbar_place(a, b, c, id | 0x18, id | 0x19, id | 0x17, id | 0x16, id | 0x14);
    if (menu->focused_item == 10 && input == 3) {
        mp_menu_play_sound(0x83);
        mp_screen_set_selection(menu, 9, 0);
        return 1;
    } else if (menu->focused_item == 9 && input == 4) {
        if (menu->widgets[10]->vt->get_count(menu->widgets[10]) > 0) {
            mp_menu_play_sound(0x82);
            mp_screen_set_selection(menu, 10, 0);
            return 1;
        }
        return 1;
    } else if (menu->focused_item == 4 && input == 1) {
        mp_menu_play_sound(5);
        mp_screen_set_selection(menu, 9, 0);
        return 1;
    } else if (menu->focused_item == 9 && input == 2) {
        mp_menu_play_sound(5);
        mp_screen_set_selection(menu, 4, 0);
        return 1;
    }
    result = mp_screen_input_selected_widget(menu, input);
    if (result != 0) {
        menu->widgets[11]->vt->set_selected(menu->widgets[11], menu->widgets[10]->vt->get_selected(menu->widgets[10]));
    }
    game_filter_menu_apply_filter(menu);
    if (result == 1) {
        return 1;
    }
    if (input == 5) {
        if (menu->focused_item == 0x10 || menu->focused_item == 0x11) {
            menu->widgets[4]->vt->set_state(menu->widgets[4], 4, 0);
            menu->widgets[5]->vt->set_state(menu->widgets[5], 4, 0);
            menu->widgets[6]->vt->set_state(menu->widgets[6], 4, 0);
            menu->widgets[7]->vt->set_state(menu->widgets[7], 4, 0);
            menu->widgets[8]->vt->set_state(menu->widgets[8], 4, 0);
            menu->widgets[9]->vt->set_state(menu->widgets[9], 4, 0);
            menu->widgets[10]->vt->set_state(menu->widgets[10], 4, 0);
            menu->widgets[16]->vt->set_state(menu->widgets[16], 3, 0);
            menu->widgets[17]->vt->set_state(menu->widgets[17], 3, 0);
            mp_screen_set_selection(menu, 10, 0);
        } else {
            menu_state->next_screen = 0x2A;
            if (menu->xA0 == 0x1B) {
                mp_menu_play_sound(0x31);
            }
        }
        return 1;
    }
    if (input == 7) {
        if (menu->focused_item == 10) {
            menu->widgets[4]->vt->set_state(menu->widgets[4], 2, 0);
            menu->widgets[5]->vt->set_state(menu->widgets[5], 2, 0);
            menu->widgets[6]->vt->set_state(menu->widgets[6], 2, 0);
            menu->widgets[7]->vt->set_state(menu->widgets[7], 2, 0);
            menu->widgets[8]->vt->set_state(menu->widgets[8], 2, 0);
            menu->widgets[9]->vt->set_state(menu->widgets[9], 2, 0);
            menu->widgets[10]->vt->set_state(menu->widgets[10], 2, 0);
            menu->widgets[16]->vt->set_state(menu->widgets[16], 4, 0);
            if (menu->x6C5 != 0) {
                menu->widgets[17]->vt->set_state(menu->widgets[17], 3, 0);
            } else {
                menu->widgets[17]->vt->set_state(menu->widgets[17], 4, 0);
            }
            mp_screen_set_selection(menu, 0x10, 0);
            mp_menu_play_sound(0x85);
        } else if (menu->focused_item == 0x10) {
            s32 row_index;

            mp_menu_play_sound(0x89);
            row_index = menu->widgets[10]->vt->get_selected(menu->widgets[10]);
            if (row_index >= 0) {
                s32 game = menu->game_ids[row_index];

                if (game >= 0) {
                    open_game(menu_state->xA4, game, menu->x9C8[row_index], online_session_state.f263 != 0 ? 4 : 0);
                    mp_menu_play_sound(0x33);
                    menu_state->next_screen = 0x10;
                    return 1;
                }
            }
        } else if (menu->focused_item == 0x11) {
            s32 row_index;

            mp_menu_play_sound(0x88);
            row_index = menu->widgets[10]->vt->get_selected(menu->widgets[10]);
            if (row_index >= 0) {
                s32 game = menu->game_ids[row_index];
                s32 other = menu->x9C8[row_index];

                if (game == -1 || other == -1) {
                    return 1;
                }
                mp_game_join_with_dialogs(other, game, 0, 0);
                return 1;
            }
        } else if (menu->focused_item == 9) {
            const char *label[1];

            mp_menu_play_sound(0x84);
            label[0] = text_get(0x1008);
            label[0] = text_get(0x1008);
            menu->widgets[10]->vt->set_options(menu->widgets[10], 1, label);
            menu->widgets[10]->vt->set_state(menu->widgets[10], 3, 0);
            menu->widgets[11]->vt->x7C(menu->widgets[11]);
            menu->widgets[11]->vt->set_state(menu->widgets[11], 3, 0);
            mp_game_list_sync_filters(menu->x260);
            menu->x6C5 = menu->widgets[8]->vt->get_selected(menu->widgets[8]) == 1;
            menu->x6C6 = 1;
        }
    }
    if (menu->focused_item == 10) {
        Names names;

        row = menu->widgets[10]->vt->get_selected(menu->widgets[10]);
        menu->widgets[11]->vt->set_scroll(menu->widgets[11], menu->widgets[10]->vt->get_scroll(menu->widgets[10]));
        menu->widgets[12]->vt->set_text(menu->widgets[12], mp_map_name_for_level(menu->map_levels[row]));
        names = (Names){ { text_get(0x2EA1), text_get(0x2EC7), text_get(0x2EC8), text_get(0x10E2), text_get(0x2EA2) } };
        if (menu->xFB8[row] == -1) {
            menu->widgets[13]->vt->set_text(menu->widgets[13], game_list_blank_text);
        } else if (menu->xFB8[row] == 0) {
            menu->widgets[13]->vt->set_text(menu->widgets[13], names.text[0]);
        } else if (menu->xFB8[row] == 3) {
            menu->widgets[13]->vt->set_text(menu->widgets[13], names.text[1]);
        } else if (menu->xFB8[row] == 4) {
            menu->widgets[13]->vt->set_text(menu->widgets[13], names.text[2]);
        } else if (menu->xFB8[row] == 1) {
            menu->widgets[13]->vt->set_text(menu->widgets[13], names.text[3]);
        } else if (menu->xFB8[row] == 2) {
            menu->widgets[13]->vt->set_text(menu->widgets[13], names.text[4]);
        }
        if (menu->x12B0[row] == -1) {
            menu->widgets[14]->vt->set_text(menu->widgets[14], game_list_blank_text);
            menu->widgets[15]->vt->set_state(menu->widgets[15], 1, 0);
        } else {
            s32 rank = menu->x12B0[row] + 0x7570;

            rank = rank > 0x7570 ? rank : 0x7571;
            menu->widgets[15]->vt->set_state(menu->widgets[15], 2, 0);
            menu->widgets[15]->vt->set_image(menu->widgets[15], rank);
        }
    } else if (menu->focused_item != 0x10 && menu->focused_item != 0x11) {
        menu->widgets[12]->vt->set_text(menu->widgets[12], game_list_blank_text);
        menu->widgets[13]->vt->set_text(menu->widgets[13], game_list_blank_text);
        menu->widgets[14]->vt->set_text(menu->widgets[14], game_list_blank_text);
        menu->widgets[15]->vt->set_state(menu->widgets[15], 1, 0);
    }
    if (menu->focused_item != -1) {
        mp_screen_set_hint(menu, menu->widgets[menu->focused_item]->vt->get_hint(menu->widgets[menu->focused_item]));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    return 0;
}
