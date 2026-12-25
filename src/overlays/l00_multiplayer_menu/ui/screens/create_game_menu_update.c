#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct VObj VObj;
typedef struct VTable {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    void (*x24)(VObj *, s32, s32);
    u8 pad28[0x44 - 0x28];
    s32 (*x44)(VObj *);
    u8 pad48[0x8C - 0x48];
    s32 (*x8C)(VObj *);
    s32 (*x90)(VObj *);
    s32 (*x94)(VObj *);
    u8 pad98[0xA4 - 0x98];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
    u8 padAC[0xC0 - 0xAC];
    s32 (*xC0)(VObj *);
    u8 padC4[0xD4 - 0xC4];
    void (*xD4)(VObj *, s32);
    s32 (*xD8)(VObj *);
    s32 (*xDC)(VObj *);
    u8 padE0[0xE8 - 0xE0];
    void (*xE8)(VObj *, char *);
    u8 padEC[0x11C - 0xEC];
    s32 (*x11C)(VObj *, s32);
    f32 (*x120)(VObj *);
} VTable;

struct VObj {
    u8 pad0[4];
    s32 x4;
    u8 pad8[0x18 - 8];
    char x18[0x40];
    VTable *vt;
    u8 pad5C[0x128 - 0x5C];
    s32 x128;
    u8 pad12C[0x49C - 0x12C];
    u8 x49C;
    u8 x49D;
};

typedef struct Self {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB0 - 0xA4];
    VObj *xB0[2];
    VObj *name_widget;
    VObj *mode_widget;
    VObj *map_widget;
    VObj *xC4;
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    VObj *xD4;
    VObj *xD8;
    VObj *xDC;
    VObj *xE0;
    VObj *xE4;
    VObj *xE8;
    VObj *xEC;
    VObj *xF0;
    VObj *xF4;
    VObj *xF8;
    VObj *xFC;
    VObj *x100;
    VObj *x104;
    VObj *x108;
    VObj *x10C;
    VObj *x110;
    VObj *x114;
    VObj *x118;
    VObj *x11C;
    VObj *x120;
    VObj *x124;
    VObj *x128;
    VObj *x12C;
    VObj *x130;
    VObj *x134;
    VObj *option_table;
    VObj *x13C;
    VObj *x140;
    VObj *x144;
    VObj *x148;
    VObj *x14C;
    VObj *x150;
    VObj *x154;
    VObj *x158;
    VObj *x15C;
    VObj *x160;
    VObj *x164;
    VObj *x168;
    VObj *x16C;
    VObj *x170;
    VObj *x174;
    VObj *x178;
    VObj *x17C;
    VObj *x180;
    VObj *x184;
    VObj *x188;
    VObj *x18C;
    VObj *x190;
    VObj *x194;
    VObj *x198;
    VObj *x19C;
    VObj *x1A0;
    VObj *x1A4;
    VObj *x1A8;
    VObj *x1AC;
    VObj *x1B0;
    VObj *x1B4;
    VObj *x1B8;
    VObj *x1BC;
    VObj *x1C0;
    VObj *x1C4;
    VObj *x1C8;
    VObj *x1CC;
    VObj *x1D0;
    VObj *x1D4;
    VObj *x1D8;
    VObj *x1DC;
    VObj *x1E0;
    VObj *x1E4;
    VObj *x1E8;
    VObj *x1EC;
    VObj *x1F0;
    VObj *x1F4;
    VObj *x1F8;
    VObj *x1FC;
    VObj *x200;
    VObj *x204;
    VObj *x208;
    VObj *x20C;
    VObj *x210;
    VObj *x214;
    VObj *x218;
    VObj *x21C;
    VObj *x220;
    VObj *x224;
    VObj *x228;
    VObj *x22C;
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
} Self;

typedef struct Popup {
    u8 pad0[0xA8];
    u8 xA8;
} Popup;

typedef struct Ctx {
    u8 pad0[0x100];
    void *x100;
    u8 pad104[4];
    Popup *x108;
    u8 pad10C[0x118 - 0x10C];
    s32 next_screen;
} Ctx;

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

extern Ctx *mp_menu_manager;
extern u8 D_00220A60;
extern s32 D_00220A94;
extern s32 D_00220A98;
extern char D_00220F50[];
extern char D_00220F58[];
extern Session *mp_session;
extern Local mp_lobby_slots[];

extern void *libc_memset(void *, s32, s32);
extern char *func_0011A5D0(char *, const char *);
extern char *libc_strcpy(char *, const char *);
extern s32 libc_strlen(const char *);
extern char *libc_strncpy(char *, const char *, s32);
extern s32 text_get(s32);
extern void func_L00_0070B098(void);
extern void mp_lobby_disband(void);
extern s32 mp_lobby_move_to_new_channel(void);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 func_L00_00719B80(void *, char *, char *, s32, s32, s32, s32, s32, s32);
extern void func_L00_00719DF8(void *, s32 *, s32);
extern void func_L00_00719E70(void *, void *, s32);
extern void func_L00_00719EE8(void);
extern void func_L00_0071ABD8(void *, s32);
extern s32 func_L00_0071AC10(void *);
extern char *func_L00_0071AC50(void *);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_0071BA48(Self *, u32);
extern void func_L00_0072D140(Self *);
extern s32 func_L00_0072D1E0(Self *);
extern void create_game_menu_set_mode_options(Self *);
extern void create_game_menu_apply_map(Self *);
extern s32 func_L00_0073D940(s32);
extern void func_L00_0073D990(s32, s32, s32);
extern s32 func_L00_007644A8(s32);
extern s32 text_fit_length(const char *, s32, const char *, f32);
extern void func_L00_007647B0(s32);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 *func_L00_00764E48(s32);

/* The window on top of the menu, if it is open. */
static inline Popup *open_popup(Ctx *ctx)
{
    Popup *popup = ctx->x108;
    Popup *open = NULL;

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
static inline s32 ask_text(Ctx *ctx, char *title, char *text, s32 start, s32 size, s32 a, s32 b, s32 last)
{
    return func_L00_00719B80(ctx, title, text, start, size, a, b, 0, last);
}

/* Runs the game set-up page for one input: refreshes its controls, edits the game's name, then leaves, accepts or opens the page the input asks for. */
s32 create_game_menu_update(Self *menu, s32 input)
{
    s32 result = 0;
    Ctx *g = mp_menu_manager;
    s32 a, b, c, id_base;
    VObj *mode_option;
    s32 option_height;
    s32 i;

    a = menu->option_table->vt->x90(menu->option_table);
    b = menu->option_table->vt->x8C(menu->option_table);
    c = menu->option_table->vt->x94(menu->option_table);
    id_base = menu->gui_id_base;
    func_L00_00764958(a, b, c, id_base | 0x18, id_base | 0x19, id_base | 0x17, id_base | 0x16, id_base | 0x14);

    if (menu->xD0->vt->xA8(menu->xD0) == 0) {
        menu->x140->vt->x20(menu->x140, 3, 0);
    } else {
        menu->x140->vt->x20(menu->x140, 4, 0);
    }
    if (menu->xD0->x4 != 3) {
        menu->x74C = menu->xD0->vt->xA8(menu->xD0) != 0;
    }
    if (menu->map_widget->vt->xA8(menu->map_widget) == func_L00_007644A8(0x29) || menu->map_widget->vt->xA8(menu->map_widget) == func_L00_007644A8(0x30)) {
        if (menu->focused_item == 8) {
            if (input == 7 || input == 3 || input == 4) {
                result = 1;
            }
        }
    } else if (menu->option_table->vt->xA8(menu->option_table) == 5) {
        if (input == 7 || input == 3 || input == 4) {
            if (menu->x74C == 0) {
                for (i = 0; i < 4; i++) {
                    menu->x748[i] = 1;
                }
            }
        }
    }

    if (menu->focused_item == 0x22 && input == 7 && menu->option_table->vt->xA8(menu->option_table) == 0) {
        if (open_popup(mp_menu_manager) == NULL) {
            void *field = mp_menu_manager->x100;
            s32 saved = func_L00_0071AC10(field);
            s32 size = menu->name_widget->x128;
            s32 answer = ask_text(mp_menu_manager, menu->name_widget->x18, menu->game_name, 0, size, menu->name_widget->x49C, menu->name_widget->x49D, 1);

            func_L00_0071ABD8(field, saved);
            if (answer == 1) {
                char text[0x50];
                s32 length, width, fit;
                f32 scale;

                libc_strcpy(menu->game_name, func_L00_0071AC50(field));
                libc_memset(text, 0, sizeof(text));
                length = libc_strlen(menu->game_name);
                width = menu->name_widget->vt->x11C(menu->name_widget, menu->gui_id_base);
                scale = menu->name_widget->vt->x120(menu->name_widget);
                fit = text_fit_length(menu->game_name, (s32)(width * 0.6f), D_00220F50, scale);
                libc_strncpy(text, menu->game_name, fit);
                if (fit < length) {
                    func_0011A5D0(text, D_00220F58);
                }
                menu->name_widget->vt->xE8(menu->name_widget, text);
            }
        }
        result = 1;
    }

    if (menu->mode_widget->vt->xA8(menu->mode_widget) == 0) {
        if (menu->xF8->vt->xA8(menu->xF8) == 1) {
            menu->xE8->vt->x24(menu->xE8, 3, 0);
            menu->xE4->vt->x24(menu->xE4, 0, 0);
            menu->xEC->vt->x24(menu->xEC, 0, 0);
        } else if (menu->xF8->vt->xA8(menu->xF8) == 2) {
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
        result = func_L00_0071B550(menu, input);
    }

    mode_option = NULL;
    option_height = 0;
    if (menu->mode_widget->vt->xA8(menu->mode_widget) == 0) {
        mode_option = menu->xE8;
        option_height = 0x46;
    } else if (menu->mode_widget->vt->xA8(menu->mode_widget) == 1) {
        mode_option = menu->x118;
        option_height = 0x3C;
    } else if (menu->mode_widget->vt->xA8(menu->mode_widget) == 2) {
        mode_option = menu->x12C;
        option_height = 0xA;
    } else if (menu->mode_widget->vt->xA8(menu->mode_widget) == 3) {
        mode_option = menu->x108;
        option_height = 3;
    } else if (menu->mode_widget->vt->xA8(menu->mode_widget) == 4) {
        mode_option = menu->xFC;
        option_height = 0xA;
    }

    if (mode_option != NULL) {
        if (menu->xC8->vt->xDC(menu->xC8) != 0) {
            if (menu->xC8->vt->xD8(menu->xC8) == 0 && mode_option->vt->xD8(mode_option) == 0) {
                mode_option->vt->xD4(mode_option, option_height);
            }
        } else if (mode_option->vt->xDC(mode_option) != 0) {
            if (mode_option->vt->xD8(mode_option) == 0 && menu->xC8->vt->xD8(menu->xC8) == 0) {
                menu->xC8->vt->xD4(menu->xC8, 0x14);
            }
        } else if (menu->xC8->vt->xD8(menu->xC8) == 0 && mode_option->vt->xD8(mode_option) == 0) {
            menu->xC8->vt->xD4(menu->xC8, 0x14);
        }
    }

    if (menu->mode_widget->vt->xA8(menu->mode_widget) == 4) {
        if (menu->x100->vt->xC0(menu->x100) != 0) {
            if (menu->x100->vt->xA8(menu->x100) == 1) {
                menu->xFC->vt->xD4(menu->xFC, 0);
            }
        } else if (menu->xFC->vt->xD8(menu->xFC) != 0) {
            menu->x100->vt->xA4(menu->x100, 0);
        }
    }

    if (menu->mode_widget->vt->xC0(menu->mode_widget) != 0) {
        create_game_menu_set_mode_options(menu);
    }
    if (menu->map_widget->vt->xC0(menu->map_widget) != 0) {
        create_game_menu_apply_map(menu);
    }
    func_L00_0072D140(menu);

    if (input == 5) {
        s32 none = -1;
        s32 leave = 1;

        if (is_valid(mp_lobby_slots[0].id) && is_owner(none)) {
            if (mp_lobby_move_to_new_channel() != 0) {
                mp_menu_manager->next_screen = 0x1C;
                leave = 0;
            } else {
                s32 title = text_get(0x3105);

                mp_menu_show_message_box(g, title, text_get(0x3639), 4, (s32)func_L00_00719EE8, 0, 0, 0.6f);
                mp_lobby_disband();
            }
        }
        if (D_00220A60 != 0) {
            s32 title = text_get(0x3422);

            if (mp_menu_show_message_box(g, title, text_get(0x3423), 3, 0, 0, 0, 0.6f) == 2) {
                leave = 0;
            } else {
                func_L00_0070B098();
            }
        }
        if (leave) {
            mp_menu_manager->next_screen = 0x2A;
            if (menu->xA0 == 0x1B) {
                func_L00_007647B0(0x2E);
            }
            if (menu->x2A0 != 0) {
                s32 k;

                for (k = 0; k < menu->x708; k++) {
                    func_L00_0073D940(menu->x70C[k]);
                }
            }
        }
        result = 1;
    } else if (input == 7 && menu->focused_item == 0x23) {
        func_L00_007647B0(0x53);
        func_L00_00719E70(mp_menu_manager, menu->x734, 0);
    } else if (input == 7 && menu->focused_item == 0x24) {
        s32 buf[4];
        s32 *p = func_L00_00764E48(menu->map_widget->vt->xA8(menu->map_widget));
        s32 j, j2;

        for (j = 0; j < 4; j++) {
            if (p[j] == 0) {
                buf[j] = -1;
            } else {
                buf[j] = menu->x748[j] == 1;
            }
        }
        func_L00_007647B0(0x54);
        func_L00_00719DF8(mp_menu_manager, buf, 0);
        for (j2 = 0; j2 < 4; j2++) {
            if (buf[j2] != -1) {
                menu->x748[j2] = buf[j2] == 1;
            }
        }
    } else if (input == 6 || (input == 7 && menu->focused_item == 0x25)) {
        func_L00_007647B0(0x2F);
        if (func_L00_0072D1E0(menu) != 0) {
            s32 first = D_00220A94;
            s32 second = D_00220A98;

            if (menu->x2A0 != 0) {
                s32 k;

                for (k = 0; k < menu->x708; k++) {
                    func_L00_0073D990(menu->x70C[k], first, second);
                }
            }
            result = 1;
        }
    }

    if (menu->focused_item != -1) {
        func_L00_0071BA48(menu, menu->xB0[menu->focused_item]->vt->x44(menu->xB0[menu->focused_item]));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    return result;
}
