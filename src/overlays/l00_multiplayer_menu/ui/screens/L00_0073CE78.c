#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Item Item;
typedef struct {
    u8 _p0[0x20];
    void (*f20)(Item *, s32, s32);
    u8 _p24[0x60 - 0x24];
    void (*f60)(Item *, s32, s32);
    u8 _p64[0xE8 - 0x64];
    void (*fE8)(Item *, char *);
    u8 _pEC[0x110 - 0xEC];
    s32 (*f110)(Item *, s32);
} ItemVt;
struct Item {
    u8 _p0[0x58];
    ItemVt *vt;
};

typedef struct {
    u8 _p0[0xB0];
    Item *items[0x60];
    s32 f230;
    u8 _p234[0x240 - 0x234];
    s32 f240;
    u8 _p244[0x260 - 0x244];
    char f260[10][16];
    s32 f300[10];
    s32 f328[10];
} Self;

typedef struct {
    u8 _p0[8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 _p24[0x500 - 0x24];
    s32 f500[10];
    u8 _p528[0x6A4 - 0x528];
    s16 f6A4[10];
    s16 f6B8[10];
    s16 f6CC[10];
    u8 _p6E0[0x71C - 0x6E0];
    u8 f71C[10];
    u8 _p726[0x744 - 0x726];
    u8 f744[10];
    u8 f74E[10];
    f32 f758[10];
    f32 f780[10];
} Result;

typedef struct {
    char f0[10][16];
    u8 _pA0[0x104 - 0xA0];
    u8 f104[10];
} Players;

typedef struct {
    u8 _p0[0x10];
    s32 f10;
    u8 _p14[0x19C - 0x14];
    u8 f19C[16];
    u8 _p1AC[0x25C - 0x1AC];
    s32 f25C;
} Net;

typedef struct {
    char *a;
    char *b;
} Pair;

typedef struct {
    Pair p[5];
} Pairs;

extern Net online_session_state;
extern Result match_results;
extern s32 D_0021DA78;
extern Players *match_setup;
extern char D_00221118[];
extern char D_00221140[];
extern char D_00221148[];
extern char D_00221150[];
extern char D_00221160[];
extern char D_003D3AE0[];
extern char D_003D3B20[];
extern s32 D_003D3B60[10];

extern void match_results_menu_sort_players(Self *);
extern void func_L00_005FED90(s32, s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern char *func_L00_006F5728(s32);
extern void func_L00_0073D8A8(Self *, s32);
extern s32 gui_element_set_text_level(s32, char *);
extern s32 gui_element_set_color_level(s32, s32);
extern void gui_element_set_visible(s32, s32);
extern void *libc_memset(void *, s32, s32);
extern void func_L00_0073CD78(void);
extern s32 libc_strlen(char *);
extern s32 func_00498918(s32, s32);
extern void func_L00_00764E88(f32, char *, s32, s32, Item *);
extern s32 mp_player_weighted_score(Result *, s32);

/* The number of a text on this screen. */
static inline s32 tag(Self *self, s32 id) {
    return self->f240 | id;
}

/* Fills the results screen of an online match: the music, the winner, the time, the map, the headings of the columns
 * and one row for each player in the order of the places. */
void func_L00_0073CE78(Self *self) {
    s32 place;
    s32 slot;
    s32 i;

    if (match_setup == 0) {
        return;
    }
    match_results_menu_sort_players(self);
    place = -1;
    slot = -1;
    for (i = 0; i < 10; i++) {
        s32 id = self->f328[i];

        if (match_setup->f104[id] == online_session_state.f10) {
            slot = id;
            place = i;
            break;
        }
    }
    if (match_results.f1C == -1 && match_results.f20 == -1) {
        func_L00_005FED90(0, 0, 0x400);
    } else if ((slot >= 0 && match_results.f500[slot] == match_results.f1C) || slot == match_results.f20) {
        func_L00_005FED90(2, 2, 0x400);
    } else {
        func_L00_005FED90(3, 3, 0x400);
    }
    if (online_session_state.f25C == 0) {
        u8 *end = &online_session_state.f19C[14];

        online_session_state.f19C[15] = 0;
        while (end > online_session_state.f19C && *end == ' ') {
            *end-- = 0;
        }
    }
    if (match_results.f20 != -1) {
        libc_sprintf(D_003D3AE0, D_00221148, match_setup->f0[match_results.f20], text_get(0x2CF0));
    } else if (match_results.f1C != -1) {
        libc_sprintf(D_003D3AE0, text_get(0x1B9F), func_L00_006F5728(match_results.f1C));
    } else {
        libc_sprintf(D_003D3AE0, D_00221140, text_get(0x3477));
    }
    func_L00_0073D8A8(self, -1);
    gui_element_set_text_level(tag(self, 0x70), D_003D3AE0);
    gui_element_set_visible(tag(self, 0x70), 1);
    gui_element_set_visible(tag(self, 0x36), 0);
    gui_element_set_visible(tag(self, 0x31), 0);
    gui_element_set_visible(tag(self, 0x35), 0);
    gui_element_set_visible(tag(self, 0x30), 0);
    {
        s32 ms = match_results.f10;
        s32 min = ms / 60000;
        s32 sec = ms % 60000 / 1000;

        libc_sprintf(D_003D3B20, D_00221150, min, sec);
    }
    self->items[0]->vt->fE8(self->items[0], D_003D3B20);
    {
        s32 map = D_0021DA78;

        if (map >= 50) {
            map -= 10;
        }
        if (map >= 50) {
            map = 49;
        }
        if (map < 40) {
            map = 40;
        }
        self->items[5]->vt->f110(self->items[5], map + 7);
    }
    self->items[5]->vt->f60(self->items[5], 1, 1);
    {
        Pairs heads = {{{text_get(0xF37), text_get(0x2ED9)},
                        {text_get(0x11C3), text_get(0x1765)},
                        {0, 0},
                        {text_get(0x2EDA), 0},
                        {text_get(0x2EDB), 0}}};

        self->items[20]->vt->fE8(self->items[20], heads.p[match_results.f8].a);
        self->items[21]->vt->fE8(self->items[21], heads.p[match_results.f8].b);
        {
            char text[0x28];
            s32 ids[10] = {0x28, 0x27, 0x26, 0x25, 0x24, 0x23, 0x22, 0x21, 0x20, 0x1F};
            s32 row;

            libc_memset(D_003D3B60, 0, 0x28);
            if (match_results.f8 == 3 && match_results.f18 != 0) {
                func_L00_0073CD78();
            }
            for (row = 0; row < 10; row++) {
                s32 id = self->f328[row];
                char *name = self->f260[id];

                if (row < 10 && libc_strlen(name) != 0) {
                    gui_element_set_color_level(tag(self, ids[row]), func_00498918(match_results.f500[id], 0));
                    gui_element_set_visible(tag(self, ids[row]), 1);
                    func_L00_00764E88(0.95f, name, 1, tag(self, ids[row]), self->items[7 + row]);
                    self->items[7 + row]->vt->f20(self->items[7 + row], 4, 0);
                    libc_sprintf(text, "%d", match_results.f6A4[id] - match_results.f6CC[id]);
                    self->items[row * 4 + 22]->vt->fE8(self->items[row * 4 + 22], text);
                    libc_sprintf(text, "%d", match_results.f6B8[id]);
                    self->items[row * 4 + 23]->vt->fE8(self->items[row * 4 + 23], text);
                    switch (match_results.f8) {
                    case 0:
                        libc_sprintf(text, "%d", match_results.f71C[id]);
                        self->items[row * 4 + 24]->vt->fE8(self->items[row * 4 + 24], text);
                        libc_sprintf(text, "%d", mp_player_weighted_score(&match_results, id));
                        self->items[row * 4 + 25]->vt->fE8(self->items[row * 4 + 25], text);
                        break;
                    case 1:
                        libc_sprintf(text, "%d", match_results.f744[id]);
                        self->items[row * 4 + 24]->vt->fE8(self->items[row * 4 + 24], text);
                        libc_sprintf(text, "%d", match_results.f74E[id]);
                        self->items[row * 4 + 25]->vt->fE8(self->items[row * 4 + 25], text);
                        break;
                    case 2:
                        self->items[row * 4 + 24]->vt->fE8(self->items[row * 4 + 24], 0);
                        self->items[row * 4 + 25]->vt->fE8(self->items[row * 4 + 25], 0);
                        break;
                    case 3: {
                        s32 time = match_results.f758[id];
                        s32 min = time / 60;
                        s32 sec = time % 60;

                        if (min != 0 || sec != 0) {
                            sec += D_003D3B60[match_results.f500[id]];
                            D_003D3B60[match_results.f500[id]] = 0;
                        }
                        libc_sprintf(text, D_00221160, min, sec);
                        self->items[row * 4 + 24]->vt->fE8(self->items[row * 4 + 24], text);
                        self->items[row * 4 + 25]->vt->fE8(self->items[row * 4 + 25], 0);
                        break;
                    }
                    case 4: {
                        s32 time = match_results.f780[id];

                        libc_sprintf(text, D_00221160, time / 60, time % 60);
                        self->items[row * 4 + 24]->vt->fE8(self->items[row * 4 + 24], text);
                        self->items[row * 4 + 25]->vt->fE8(self->items[row * 4 + 25], 0);
                        break;
                    }
                    }
                } else {
                    if (row < 10) {
                        gui_element_set_visible(tag(self, ids[row]), 0);
                    }
                    self->items[7 + row]->vt->fE8(self->items[7 + row], D_00221118);
                    self->items[7 + row]->vt->f20(self->items[7 + row], 1, 0);
                }
            }
        }
    }
    self->f230 = place + 7;
}
