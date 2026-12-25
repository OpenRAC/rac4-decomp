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
    u8 _p114[0x120 - 0x114];
    f32 (*f120)(Item *);
} ItemVt;
struct Item {
    u8 _p0[0x58];
    ItemVt *vt;
};

typedef struct {
    u8 _p0[0xB0];
    Item *items[0x60];
    u8 _p230[0x240 - 0x230];
    s32 f240;
    u8 _p244[0x260 - 0x244];
    char f260[10][16];
    u8 _p300[0x468 - 0x300];
    s32 f468[10];
    s32 f490;
    u8 _p494[4];
    s32 f498;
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
    u8 _p24[0x410 - 0x24];
    char f410[10][16];
    u8 _p4B0[0x500 - 0x4B0];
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
    char *a;
    char *b;
} Pair;

typedef struct {
    Pair p[5];
} Pairs;

extern Result match_results;
extern char D_00221230[];
extern char D_00221238[];
extern char D_00221240[];
extern char D_00221248[];
extern char D_00221250[];
extern char D_00221258[];
extern char D_00221260[];
extern char D_00221268[];
extern char D_00221270[];
extern char D_003D3B88[];
extern char D_003D3BC8[];
extern s32 D_003D3C08[10];

extern void func_L00_007454A0(Self *);
extern void func_L00_005FED90(s32, s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern char *func_L00_006F5728(s32);
extern void func_L00_00746378(Self *, s32);
extern void func_L00_007463F8(Self *);
extern s32 gui_element_set_text_level(s32, char *);
extern s32 gui_element_set_color_level(s32, s32);
extern f32 func_L00_0069C148(s32);
extern void gui_element_set_visible(s32, s32);
extern void *libc_memset(void *, s32, s32);
extern void func_L00_007459C8(void);
extern s32 libc_strlen(char *);
extern char *libc_strncpy(char *, char *, s32);
extern char *func_0011A5D0(char *, char *);
extern s32 func_00498918(s32, s32);
extern s32 text_fit_length(char *, s32, char *, f32);
extern s32 mp_player_weighted_score(Result *, s32);

/* The number of a text on this screen. */
static inline s32 tag(Self *self, s32 id) {
    return self->f240 | id;
}

/* Fills the results screen of a match: the music, the winner, the time, the headings of the columns and one row for
 * each player in the order of the places, with long names cut short. */
void func_L00_00745AC8(Self *const self) {
    func_L00_007454A0(self);
    self->f498 = 0;
    self->f490 = match_results.f8;
    if (match_results.f1C == -1 && match_results.f20 == -1) {
        func_L00_005FED90(0, 0, 0x400);
    } else {
        func_L00_005FED90(2, 2, 0x400);
    }
    if (match_results.f20 != -1) {
        libc_sprintf(D_003D3B88, D_00221230, match_results.f410[match_results.f20], text_get(0x2CF0));
    } else if (match_results.f1C != -1) {
        libc_sprintf(D_003D3B88, text_get(0x1B9F), func_L00_006F5728(match_results.f1C));
    } else {
        libc_sprintf(D_003D3B88, D_00221238, text_get(0x3477));
    }
    func_L00_00746378(self, -1);
    gui_element_set_text_level(tag(self, 0x70), D_003D3B88);
    gui_element_set_visible(tag(self, 0x70), 1);
    {
        s32 ms = match_results.f10;
        s32 min = ms / 60000;
        s32 sec = ms % 60000 / 1000;

        libc_sprintf(D_003D3BC8, D_00221240, min, sec);
    }
    self->items[0]->vt->fE8(self->items[0], D_003D3BC8);
    func_L00_007463F8(self);
    {
        Pairs heads = {{{text_get(0xF37), text_get(0x2ED9)},
                        {text_get(0x11C3), text_get(0x1765)},
                        {0, 0},
                        {text_get(0x2EDA), 0},
                        {text_get(0x2EDB), 0}}};

        self->items[10]->vt->fE8(self->items[10], heads.p[self->f490].a);
        self->items[11]->vt->fE8(self->items[11], heads.p[self->f490].b);
        {
            char text[0x28];
            s32 ids[10] = {0x28, 0x27, 0x26, 0x25, 0x24, 0x23, 0x22, 0x21, 0x20, 0x1F};
            s32 row;

            libc_memset(D_003D3C08, 0, 0x28);
            if (match_results.f8 == 3 && match_results.f18 != 0) {
                func_L00_007459C8();
            }
            for (row = 0; row < 10; row++) {
                s32 id = self->f468[row];
                char *name = self->f260[id];

                if (row < 10) {
                    if (libc_strlen(name) != 0) {
                        char shown[0x50];
                        s32 length;
                        s32 width;
                        s32 fit;
                        f32 size;
                        char *dots;
                        char *wide;

                        gui_element_set_color_level(tag(self, ids[row]), func_00498918(match_results.f500[id], 0));
                        gui_element_set_visible(tag(self, ids[row]), 1);
                        libc_memset(shown, 0, 0x50);
                        length = libc_strlen(name);
                        dots = D_00221248;
                        wide = D_00221250;
                        if (length >= 2 && ((u8 *)name)[length - 2] == '~' && ((u8 *)name)[length - 1] == '2') {
                            dots = D_00221258;
                            wide = D_00221260;
                        }
                        width = func_L00_0069C148(tag(self, ids[row])) * 512.0f;
                        size = self->items[row * 5 + 12]->vt->f120(self->items[row * 5 + 12]);
                        fit = text_fit_length(name, width * 0.95f, wide, size);
                        libc_strncpy(shown, name, fit);
                        if (fit < length) {
                            func_0011A5D0(shown, dots);
                        }
                        self->items[row * 5 + 12]->vt->fE8(self->items[row * 5 + 12], shown);
                        libc_sprintf(text, D_00221268, match_results.f6A4[id] - match_results.f6CC[id]);
                        self->items[row * 5 + 13]->vt->fE8(self->items[row * 5 + 13], text);
                        libc_sprintf(text, D_00221268, match_results.f6B8[id]);
                        self->items[row * 5 + 14]->vt->fE8(self->items[row * 5 + 14], text);
                        switch (self->f490) {
                        case 0:
                            libc_sprintf(text, D_00221268, match_results.f71C[id]);
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], text);
                            libc_sprintf(text, D_00221268, mp_player_weighted_score(&match_results, id));
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], text);
                            break;
                        case 1:
                            libc_sprintf(text, D_00221268, match_results.f744[id]);
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], text);
                            libc_sprintf(text, D_00221268, match_results.f74E[id]);
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], text);
                            break;
                        case 2:
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], 0);
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], 0);
                            break;
                        case 3: {
                            s32 time = match_results.f758[id];
                            s32 min = time / 60;
                            s32 sec = time % 60;

                            if (min != 0 || sec != 0) {
                                sec += D_003D3C08[match_results.f500[id]];
                                D_003D3C08[match_results.f500[id]] = 0;
                            }
                            libc_sprintf(text, D_00221270, min, sec);
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], text);
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], 0);
                            break;
                        }
                        case 4: {
                            s32 time = match_results.f780[id];

                            libc_sprintf(text, D_00221270, time / 60, time % 60);
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], text);
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], 0);
                            break;
                        }
                        }
                    } else {
                        gui_element_set_visible(tag(self, ids[row]), 0);
                    }
                }
            }
        }
    }
}
