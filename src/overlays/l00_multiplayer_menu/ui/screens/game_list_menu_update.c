#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct VObj VObj;

typedef struct VTable {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x44 - 0x24];
    s32 (*x44)(VObj *);
    u8 pad48[0x7C - 0x48];
    void (*x7C)(VObj *);
    void (*x80)(VObj *, s32, const char **);
    u8 pad84[0x88 - 0x84];
    void (*x88)(VObj *, s32);
    s32 (*x8C)(VObj *);
    s32 (*x90)(VObj *);
    s32 (*x94)(VObj *);
    u8 pad98[0xA4 - 0x98];
    void (*xA4)(VObj *, s32);
    s32 (*xA8)(VObj *);
    u8 padAC[0xE8 - 0xAC];
    void (*xE8)(VObj *, const char *);
    u8 padEC[0x110 - 0xEC];
    void (*x110)(VObj *, s32);
} VTable;

struct VObj {
    u8 pad0[0x58];
    VTable *vt;
};

typedef struct Self {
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
    s32 xCC0[(0xFB8 - 0xCC0) / 4];
    s32 xFB8[(0x12B0 - 0xFB8) / 4];
    s32 x12B0[1];
} Self;

typedef struct {
    u8 pad0[0x260];
    s32 game_id;
    s32 x264;
    s32 x268;
} Game;

typedef struct Ctx {
    u8 pad0[0xA4];
    Game *xA4;
    u8 padA8[0x118 - 0xA8];
    s32 next_screen;
} Ctx;

typedef struct {
    u8 pad0[0x263];
    u8 f263;
} Session;

typedef struct {
    const char *text[5];
} Names;

extern Session online_session_state;
extern Ctx *mp_menu_manager;
extern char D_00221088[];

extern void game_list_menu_refresh(Self *);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_007647B0(s32);
extern void mp_screen_set_selection(Self *, s32, s32);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_00735F28(Self *);
extern s32 mp_game_join_with_dialogs(s32, s32, s32, s32);
extern const char *text_get(s32);
extern void func_L00_0070CEB8(void *);
extern const char *func_L00_00764330(s32);
extern void func_L00_0071BA48(Self *, u32);

/* Tells a screen which game it shows. */
static __inline__ void open_game(Game *screen, s32 game, s32 other, s32 kind) {
    screen->game_id = game;
    screen->x264 = other;
    screen->x268 = kind;
}

/* Input of the game list screen: moves between the filters, the list and the buttons, joins or opens the chosen game and shows its details. */
s32 game_list_menu_update(Self *menu, s32 input) {
    Ctx *menu_state = mp_menu_manager;
    s32 a, b, c, id;
    s32 result;
    s32 row;

    game_list_menu_refresh(menu);
    a = menu->widgets[10]->vt->x90(menu->widgets[10]);
    b = menu->widgets[10]->vt->x8C(menu->widgets[10]);
    c = menu->widgets[10]->vt->x94(menu->widgets[10]);
    id = menu->gui_id_base;
    func_L00_00764958(a, b, c, id | 0x18, id | 0x19, id | 0x17, id | 0x16, id | 0x14);
    if (menu->focused_item == 10 && input == 3) {
        func_L00_007647B0(0x83);
        mp_screen_set_selection(menu, 9, 0);
        return 1;
    } else if (menu->focused_item == 9 && input == 4) {
        if (menu->widgets[10]->vt->x94(menu->widgets[10]) > 0) {
            func_L00_007647B0(0x82);
            mp_screen_set_selection(menu, 10, 0);
            return 1;
        }
        return 1;
    } else if (menu->focused_item == 4 && input == 1) {
        func_L00_007647B0(5);
        mp_screen_set_selection(menu, 9, 0);
        return 1;
    } else if (menu->focused_item == 9 && input == 2) {
        func_L00_007647B0(5);
        mp_screen_set_selection(menu, 4, 0);
        return 1;
    }
    result = func_L00_0071B550(menu, input);
    if (result != 0) {
        menu->widgets[11]->vt->xA4(menu->widgets[11], menu->widgets[10]->vt->xA8(menu->widgets[10]));
    }
    func_L00_00735F28(menu);
    if (result == 1) {
        return 1;
    }
    if (input == 5) {
        if (menu->focused_item == 0x10 || menu->focused_item == 0x11) {
            menu->widgets[4]->vt->x20(menu->widgets[4], 4, 0);
            menu->widgets[5]->vt->x20(menu->widgets[5], 4, 0);
            menu->widgets[6]->vt->x20(menu->widgets[6], 4, 0);
            menu->widgets[7]->vt->x20(menu->widgets[7], 4, 0);
            menu->widgets[8]->vt->x20(menu->widgets[8], 4, 0);
            menu->widgets[9]->vt->x20(menu->widgets[9], 4, 0);
            menu->widgets[10]->vt->x20(menu->widgets[10], 4, 0);
            menu->widgets[16]->vt->x20(menu->widgets[16], 3, 0);
            menu->widgets[17]->vt->x20(menu->widgets[17], 3, 0);
            mp_screen_set_selection(menu, 10, 0);
        } else {
            menu_state->next_screen = 0x2A;
            if (menu->xA0 == 0x1B) {
                func_L00_007647B0(0x31);
            }
        }
        return 1;
    }
    if (input == 7) {
        if (menu->focused_item == 10) {
            menu->widgets[4]->vt->x20(menu->widgets[4], 2, 0);
            menu->widgets[5]->vt->x20(menu->widgets[5], 2, 0);
            menu->widgets[6]->vt->x20(menu->widgets[6], 2, 0);
            menu->widgets[7]->vt->x20(menu->widgets[7], 2, 0);
            menu->widgets[8]->vt->x20(menu->widgets[8], 2, 0);
            menu->widgets[9]->vt->x20(menu->widgets[9], 2, 0);
            menu->widgets[10]->vt->x20(menu->widgets[10], 2, 0);
            menu->widgets[16]->vt->x20(menu->widgets[16], 4, 0);
            if (menu->x6C5 != 0) {
                menu->widgets[17]->vt->x20(menu->widgets[17], 3, 0);
            } else {
                menu->widgets[17]->vt->x20(menu->widgets[17], 4, 0);
            }
            mp_screen_set_selection(menu, 0x10, 0);
            func_L00_007647B0(0x85);
        } else if (menu->focused_item == 0x10) {
            s32 row_index;

            func_L00_007647B0(0x89);
            row_index = menu->widgets[10]->vt->xA8(menu->widgets[10]);
            if (row_index >= 0) {
                s32 game = menu->game_ids[row_index];

                if (game >= 0) {
                    open_game(menu_state->xA4, game, menu->x9C8[row_index], online_session_state.f263 != 0 ? 4 : 0);
                    func_L00_007647B0(0x33);
                    menu_state->next_screen = 0x10;
                    return 1;
                }
            }
        } else if (menu->focused_item == 0x11) {
            s32 row_index;

            func_L00_007647B0(0x88);
            row_index = menu->widgets[10]->vt->xA8(menu->widgets[10]);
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

            func_L00_007647B0(0x84);
            label[0] = text_get(0x1008);
            label[0] = text_get(0x1008);
            menu->widgets[10]->vt->x80(menu->widgets[10], 1, label);
            menu->widgets[10]->vt->x20(menu->widgets[10], 3, 0);
            menu->widgets[11]->vt->x7C(menu->widgets[11]);
            menu->widgets[11]->vt->x20(menu->widgets[11], 3, 0);
            func_L00_0070CEB8(menu->x260);
            menu->x6C5 = menu->widgets[8]->vt->xA8(menu->widgets[8]) == 1;
            menu->x6C6 = 1;
        }
    }
    if (menu->focused_item == 10) {
        Names names;

        row = menu->widgets[10]->vt->xA8(menu->widgets[10]);
        menu->widgets[11]->vt->x88(menu->widgets[11], menu->widgets[10]->vt->x90(menu->widgets[10]));
        menu->widgets[12]->vt->xE8(menu->widgets[12], func_L00_00764330(menu->xCC0[row]));
        names = (Names){ { text_get(0x2EA1), text_get(0x2EC7), text_get(0x2EC8), text_get(0x10E2), text_get(0x2EA2) } };
        if (menu->xFB8[row] == -1) {
            menu->widgets[13]->vt->xE8(menu->widgets[13], D_00221088);
        } else if (menu->xFB8[row] == 0) {
            menu->widgets[13]->vt->xE8(menu->widgets[13], names.text[0]);
        } else if (menu->xFB8[row] == 3) {
            menu->widgets[13]->vt->xE8(menu->widgets[13], names.text[1]);
        } else if (menu->xFB8[row] == 4) {
            menu->widgets[13]->vt->xE8(menu->widgets[13], names.text[2]);
        } else if (menu->xFB8[row] == 1) {
            menu->widgets[13]->vt->xE8(menu->widgets[13], names.text[3]);
        } else if (menu->xFB8[row] == 2) {
            menu->widgets[13]->vt->xE8(menu->widgets[13], names.text[4]);
        }
        if (menu->x12B0[row] == -1) {
            menu->widgets[14]->vt->xE8(menu->widgets[14], D_00221088);
            menu->widgets[15]->vt->x20(menu->widgets[15], 1, 0);
        } else {
            s32 rank = menu->x12B0[row] + 0x7570;

            rank = rank > 0x7570 ? rank : 0x7571;
            menu->widgets[15]->vt->x20(menu->widgets[15], 2, 0);
            menu->widgets[15]->vt->x110(menu->widgets[15], rank);
        }
    } else if (menu->focused_item != 0x10 && menu->focused_item != 0x11) {
        menu->widgets[12]->vt->xE8(menu->widgets[12], D_00221088);
        menu->widgets[13]->vt->xE8(menu->widgets[13], D_00221088);
        menu->widgets[14]->vt->xE8(menu->widgets[14], D_00221088);
        menu->widgets[15]->vt->x20(menu->widgets[15], 1, 0);
    }
    if (menu->focused_item != -1) {
        func_L00_0071BA48(menu, menu->widgets[menu->focused_item]->vt->x44(menu->widgets[menu->focused_item]));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    return 0;
}
