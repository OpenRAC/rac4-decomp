#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MenuWidget MenuWidget;
typedef struct MenuWidgetVtable {
    u8 pad0[0x20];
    void (*set_state)(MenuWidget *, s32, s32);
    void (*x24)(MenuWidget *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*x44)(MenuWidget *);
    u8 pad48[0x8C - 0x48];
    s32 (*x8C)(MenuWidget *);
    s32 (*get_scroll)(MenuWidget *);
    s32 (*get_count)(MenuWidget *);
    u8 pad98[0xA4 - 0x98];
    void (*set_selected)(MenuWidget *, s32);
    s32 (*get_selected)(MenuWidget *);
    u8 padAC[0xC0 - 0xAC];
    s32 (*xC0)(MenuWidget *);
    u8 padC4[0xD4 - 0xC4];
    void (*set_value)(MenuWidget *, s32);
    s32 (*get_value)(MenuWidget *);
    s32 (*xDC)(MenuWidget *);
    u8 padE0[0xE8 - 0xE0];
    void (*set_text)(MenuWidget *, char *);
    u8 padEC[0x11C - 0xEC];
    s32 (*get_width)(MenuWidget *, s32);
    f32 (*get_text_scale)(MenuWidget *);
} MenuWidgetVtable;

struct MenuWidget {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x18 - 8];
    char x18[0x40];
    MenuWidgetVtable *vt;
    u8 pad5C[0x128 - 0x5C];
    s32 x128;
    u8 pad12C[0x49C - 0x12C];
    u8 x49C;
    u8 x49D;
};

typedef struct CreateGameMenuUpdate {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB0 - 0xA4];
    MenuWidget *xB0[2];
    MenuWidget *name_widget;
    MenuWidget *mode_widget;
    MenuWidget *map_widget;
    MenuWidget *xC4;
    MenuWidget *xC8;
    MenuWidget *xCC;
    MenuWidget *xD0;
    MenuWidget *xD4;
    MenuWidget *xD8;
    MenuWidget *xDC;
    MenuWidget *xE0;
    MenuWidget *xE4;
    MenuWidget *xE8;
    MenuWidget *xEC;
    MenuWidget *xF0;
    MenuWidget *xF4;
    MenuWidget *xF8;
    MenuWidget *xFC;
    MenuWidget *x100;
    MenuWidget *x104;
    MenuWidget *x108;
    MenuWidget *x10C;
    MenuWidget *x110;
    MenuWidget *x114;
    MenuWidget *x118;
    MenuWidget *x11C;
    MenuWidget *x120;
    MenuWidget *x124;
    MenuWidget *x128;
    MenuWidget *x12C;
    MenuWidget *x130;
    MenuWidget *x134;
    MenuWidget *option_table;
    MenuWidget *x13C;
    MenuWidget *x140;
    MenuWidget *x144;
    MenuWidget *x148;
    MenuWidget *x14C;
    MenuWidget *x150;
    MenuWidget *x154;
    MenuWidget *x158;
    MenuWidget *x15C;
    MenuWidget *x160;
    MenuWidget *x164;
    MenuWidget *x168;
    MenuWidget *x16C;
    MenuWidget *x170;
    MenuWidget *x174;
    MenuWidget *x178;
    MenuWidget *x17C;
    MenuWidget *x180;
    MenuWidget *x184;
    MenuWidget *x188;
    MenuWidget *x18C;
    MenuWidget *x190;
    MenuWidget *x194;
    MenuWidget *x198;
    MenuWidget *x19C;
    MenuWidget *x1A0;
    MenuWidget *x1A4;
    MenuWidget *x1A8;
    MenuWidget *x1AC;
    MenuWidget *x1B0;
    MenuWidget *x1B4;
    MenuWidget *x1B8;
    MenuWidget *x1BC;
    MenuWidget *x1C0;
    MenuWidget *x1C4;
    MenuWidget *x1C8;
    MenuWidget *x1CC;
    MenuWidget *x1D0;
    MenuWidget *x1D4;
    MenuWidget *x1D8;
    MenuWidget *x1DC;
    MenuWidget *x1E0;
    MenuWidget *x1E4;
    MenuWidget *x1E8;
    MenuWidget *x1EC;
    MenuWidget *x1F0;
    MenuWidget *x1F4;
    MenuWidget *x1F8;
    MenuWidget *x1FC;
    MenuWidget *x200;
    MenuWidget *x204;
    MenuWidget *x208;
    MenuWidget *x20C;
    MenuWidget *x210;
    MenuWidget *x214;
    MenuWidget *x218;
    MenuWidget *x21C;
    MenuWidget *x220;
    MenuWidget *x224;
    MenuWidget *x228;
    MenuWidget *x22C;
    s32 focused_item;
    u8 pad234[0x240 - 0x234];
    s32 gui_id_base;
    u8 pad244[0x260 - 0x244];
    char game_name[0x40];
    u8 x2A0;
    u8 pad2A1[0x708 - 0x2A1];
    s32 x708;
    s32 x70C[10];
    u8 x734[0x14];
    u8 x748[4];
    u8 x74C;
} CreateGameMenuUpdate;

typedef struct MenuPopup {
    u8 pad0[0xA8];
    u8 xA8;
} MenuPopup;

typedef struct MpMenuManagerView {
    u8 pad0[0x100];
    void *x100;
    u8 pad104[4];
    MenuPopup *x108;
    u8 pad10C[0x118 - 0x10C];
    s32 next_screen;
} MpMenuManagerView;

typedef struct Player {
    s32 id;
} Player;

typedef struct Session {
    u8 pad0[0x34];
    Player *player;
} Session;

typedef struct Local {
    s32 id;
} Local;

typedef struct Flag {
    u8 v;
} Flag;

extern MpMenuManagerView *mp_menu_manager;
extern u8 D_00220A60;
extern s32 mp_current_game_world_id;
extern s32 mp_current_game_id;
extern char create_game_name_ellipsis_reserve[];
extern char create_game_name_ellipsis[];
extern Session *mp_session;
extern Local mp_lobby_slots[];

extern void *libc_memset(void *, s32, s32);
extern char *libc_strcat(char *, const char *);
extern char *libc_strcpy(char *, const char *);
extern s32 libc_strlen(const char *);
extern char *libc_strncpy(char *, const char *, s32);
extern s32 text_get(s32);
extern void mp_clan_challenge_send_refusal(void);
extern void mp_lobby_disband(void);
extern s32 mp_lobby_move_to_new_channel(void);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 mp_menu_show_text_entry(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern void mp_menu_show_four_toggle_screen(void *, s32 *, s32);
extern void mp_menu_show_eight_toggle_screen(void *, void *, s32);
extern void mp_lobby_must_abort(void);
extern void mp_text_entry_set_keyboard_type(void *, s32);
extern s32 mp_text_entry_adopt_keyboard(void *);
extern char *mp_text_entry_get_trimmed_text(void *);
extern s32 mp_screen_input_selected_widget(CreateGameMenuUpdate *, s32);
extern void mp_screen_set_hint(CreateGameMenuUpdate *, u32);
extern void create_game_menu_update_option_state(CreateGameMenuUpdate *);
extern s32 create_game_menu_create_game(CreateGameMenuUpdate *);
extern void create_game_menu_set_mode_options(CreateGameMenuUpdate *);
extern void create_game_menu_apply_map(CreateGameMenuUpdate *);
extern s32 create_game_menu_send_regame_failed(s32);
extern void mp_match_results_send_destination(s32, s32, s32);
extern s32 mp_map_index_by_level(s32);
extern s32 text_fit_length(const char *, s32, const char *, f32);
extern void mp_menu_play_sound(s32);
extern void mp_menu_scrollbar_place(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 *mp_map_info_get(s32);

/* The window on top of the menu, if it is open. */
static inline MenuPopup *open_popup(MpMenuManagerView *ctx)
{
    MenuPopup *popup = ctx->x108;
    MenuPopup *open = NULL;

    if (popup != NULL && popup->xA8 == 1) {
        open = popup;
    }
    return open;
}

/* Whether an id belongs to somebody. */
static inline u8 is_valid(s32 id)
{
    return ~id != 0;
}

/* Whether the session's player is the one signed in on this console. */
static inline u8 is_owner(s32 none)
{
    Flag flag;
    s32 owner = mp_session->player->id;

    flag.v = 0;
    if (owner != none) {
        flag.v = owner == mp_lobby_slots[0].id;
    }
    return flag.v;
}

/* Lets the player type into a text; one means that a new text was entered. */
static inline s32 ask_text(MpMenuManagerView *ctx, char *title, char *text, s32 start, s32 size, s32 a, s32 b, s32 last)
{
    return mp_menu_show_text_entry(ctx, title, text, start, size, a, b, 0, last);
}

/* Runs the game set-up page for one input: refreshes its controls, edits the game's name, then leaves, accepts or opens the page the input asks for. */
s32 create_game_menu_update(CreateGameMenuUpdate *menu, s32 input)
{
    s32 result = 0;
    MpMenuManagerView *g = mp_menu_manager;
    s32 a, b, c, id_base;
    MenuWidget *mode_option;
    s32 option_height;
    s32 i;

    a = menu->option_table->vt->get_scroll(menu->option_table);
    b = menu->option_table->vt->x8C(menu->option_table);
    c = menu->option_table->vt->get_count(menu->option_table);
    id_base = menu->gui_id_base;
    mp_menu_scrollbar_place(a, b, c, id_base | 0x18, id_base | 0x19, id_base | 0x17, id_base | 0x16, id_base | 0x14);

    if (menu->xD0->vt->get_selected(menu->xD0) == 0) {
        menu->x140->vt->set_state(menu->x140, 3, 0);
    } else {
        menu->x140->vt->set_state(menu->x140, 4, 0);
    }
    if (menu->xD0->x4 != 3) {
        menu->x74C = menu->xD0->vt->get_selected(menu->xD0) != 0;
    }
    if (menu->map_widget->vt->get_selected(menu->map_widget) == mp_map_index_by_level(0x29) || menu->map_widget->vt->get_selected(menu->map_widget) == mp_map_index_by_level(0x30)) {
        if (menu->focused_item == 8) {
            if (input == 7 || input == 3 || input == 4) {
                result = 1;
            }
        }
    } else if (menu->option_table->vt->get_selected(menu->option_table) == 5) {
        if (input == 7 || input == 3 || input == 4) {
            if (menu->x74C == 0) {
                for (i = 0; i < 4; i++) {
                    menu->x748[i] = 1;
                }
            }
        }
    }

    if (menu->focused_item == 0x22 && input == 7 && menu->option_table->vt->get_selected(menu->option_table) == 0) {
        if (open_popup(mp_menu_manager) == NULL) {
            void *field = mp_menu_manager->x100;
            s32 saved = mp_text_entry_adopt_keyboard(field);
            s32 size = menu->name_widget->x128;
            s32 answer = ask_text(mp_menu_manager, menu->name_widget->x18, menu->game_name, 0, size, menu->name_widget->x49C, menu->name_widget->x49D, 1);

            mp_text_entry_set_keyboard_type(field, saved);
            if (answer == 1) {
                char text[0x50];
                s32 length, width, fit;
                f32 scale;

                libc_strcpy(menu->game_name, mp_text_entry_get_trimmed_text(field));
                libc_memset(text, 0, sizeof(text));
                length = libc_strlen(menu->game_name);
                width = menu->name_widget->vt->get_width(menu->name_widget, menu->gui_id_base);
                scale = menu->name_widget->vt->get_text_scale(menu->name_widget);
                fit = text_fit_length(menu->game_name, (s32)(width * 0.6f), create_game_name_ellipsis_reserve, scale);
                libc_strncpy(text, menu->game_name, fit);
                if (fit < length) {
                    libc_strcat(text, create_game_name_ellipsis);
                }
                menu->name_widget->vt->set_text(menu->name_widget, text);
            }
        }
        result = 1;
    }

    if (menu->mode_widget->vt->get_selected(menu->mode_widget) == 0) {
        if (menu->xF8->vt->get_selected(menu->xF8) == 1) {
            menu->xE8->vt->x24(menu->xE8, 3, 0);
            menu->xE4->vt->x24(menu->xE4, 0, 0);
            menu->xEC->vt->x24(menu->xEC, 0, 0);
        } else if (menu->xF8->vt->get_selected(menu->xF8) == 2) {
            menu->xE8->vt->x24(menu->xE8, 3, 0);
            menu->xE4->vt->x24(menu->xE4, 3, 0);
            menu->xEC->vt->x24(menu->xEC, 3, 0);
        } else {
            menu->xE8->vt->x24(menu->xE8, 0, 0);
            menu->xE4->vt->x24(menu->xE4, 0, 0);
            menu->xEC->vt->x24(menu->xEC, 0, 0);
        }
    }

    if (result == 0) {
        result = mp_screen_input_selected_widget(menu, input);
    }

    mode_option = NULL;
    option_height = 0;
    if (menu->mode_widget->vt->get_selected(menu->mode_widget) == 0) {
        mode_option = menu->xE8;
        option_height = 0x46;
    } else if (menu->mode_widget->vt->get_selected(menu->mode_widget) == 1) {
        mode_option = menu->x118;
        option_height = 0x3C;
    } else if (menu->mode_widget->vt->get_selected(menu->mode_widget) == 2) {
        mode_option = menu->x12C;
        option_height = 0xA;
    } else if (menu->mode_widget->vt->get_selected(menu->mode_widget) == 3) {
        mode_option = menu->x108;
        option_height = 3;
    } else if (menu->mode_widget->vt->get_selected(menu->mode_widget) == 4) {
        mode_option = menu->xFC;
        option_height = 0xA;
    }

    if (mode_option != NULL) {
        if (menu->xC8->vt->xDC(menu->xC8) != 0) {
            if (menu->xC8->vt->get_value(menu->xC8) == 0 && mode_option->vt->get_value(mode_option) == 0) {
                mode_option->vt->set_value(mode_option, option_height);
            }
        } else if (mode_option->vt->xDC(mode_option) != 0) {
            if (mode_option->vt->get_value(mode_option) == 0 && menu->xC8->vt->get_value(menu->xC8) == 0) {
                menu->xC8->vt->set_value(menu->xC8, 0x14);
            }
        } else if (menu->xC8->vt->get_value(menu->xC8) == 0 && mode_option->vt->get_value(mode_option) == 0) {
            menu->xC8->vt->set_value(menu->xC8, 0x14);
        }
    }

    if (menu->mode_widget->vt->get_selected(menu->mode_widget) == 4) {
        if (menu->x100->vt->xC0(menu->x100) != 0) {
            if (menu->x100->vt->get_selected(menu->x100) == 1) {
                menu->xFC->vt->set_value(menu->xFC, 0);
            }
        } else if (menu->xFC->vt->get_value(menu->xFC) != 0) {
            menu->x100->vt->set_selected(menu->x100, 0);
        }
    }

    if (menu->mode_widget->vt->xC0(menu->mode_widget) != 0) {
        create_game_menu_set_mode_options(menu);
    }
    if (menu->map_widget->vt->xC0(menu->map_widget) != 0) {
        create_game_menu_apply_map(menu);
    }
    create_game_menu_update_option_state(menu);

    if (input == 5) {
        s32 none = -1;
        s32 leave = 1;

        if (is_valid(mp_lobby_slots[0].id) && is_owner(none)) {
            if (mp_lobby_move_to_new_channel() != 0) {
                mp_menu_manager->next_screen = 0x1C;
                leave = 0;
            } else {
                s32 title = text_get(0x3105);

                mp_menu_show_message_box(g, title, text_get(0x3639), 4, (s32)mp_lobby_must_abort, 0, 0, 0.6f);
                mp_lobby_disband();
            }
        }
        if (D_00220A60 != 0) {
            s32 title = text_get(0x3422);

            if (mp_menu_show_message_box(g, title, text_get(0x3423), 3, 0, 0, 0, 0.6f) == 2) {
                leave = 0;
            } else {
                mp_clan_challenge_send_refusal();
            }
        }
        if (leave) {
            mp_menu_manager->next_screen = 0x2A;
            if (menu->xA0 == 0x1B) {
                mp_menu_play_sound(0x2E);
            }
            if (menu->x2A0 != 0) {
                s32 k;

                for (k = 0; k < menu->x708; k++) {
                    create_game_menu_send_regame_failed(menu->x70C[k]);
                }
            }
        }
        result = 1;
    } else if (input == 7 && menu->focused_item == 0x23) {
        mp_menu_play_sound(0x53);
        mp_menu_show_eight_toggle_screen(mp_menu_manager, menu->x734, 0);
    } else if (input == 7 && menu->focused_item == 0x24) {
        s32 buf[4];
        s32 *p = mp_map_info_get(menu->map_widget->vt->get_selected(menu->map_widget));
        s32 j, j2;

        for (j = 0; j < 4; j++) {
            if (p[j] == 0) {
                buf[j] = -1;
            } else {
                buf[j] = menu->x748[j] == 1;
            }
        }
        mp_menu_play_sound(0x54);
        mp_menu_show_four_toggle_screen(mp_menu_manager, buf, 0);
        for (j2 = 0; j2 < 4; j2++) {
            if (buf[j2] != -1) {
                menu->x748[j2] = buf[j2] == 1;
            }
        }
    } else if (input == 6 || (input == 7 && menu->focused_item == 0x25)) {
        mp_menu_play_sound(0x2F);
        if (create_game_menu_create_game(menu) != 0) {
            s32 first = mp_current_game_world_id;
            s32 second = mp_current_game_id;

            if (menu->x2A0 != 0) {
                s32 k;

                for (k = 0; k < menu->x708; k++) {
                    mp_match_results_send_destination(menu->x70C[k], first, second);
                }
            }
            result = 1;
        }
    }

    if (menu->focused_item != -1) {
        mp_screen_set_hint(menu, menu->xB0[menu->focused_item]->vt->x44(menu->xB0[menu->focused_item]));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    return result;
}
