#include "common.h"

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

extern Result D_001E0D78;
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
extern char *func_0045E038(s32);
extern s32 func_0011D920(char *, char *, ...);
extern char *func_L00_006F5728(s32);
extern void func_L00_00746378(Self *, s32);
extern void func_L00_007463F8(Self *);
extern s32 func_L00_0069D318(s32, char *);
extern s32 func_L00_0069D408(s32, s32);
extern f32 func_L00_0069C148(s32);
extern void func_00504F68(s32, s32);
extern void *func_0011A518(void *, s32, s32);
extern void func_L00_007459C8(void);
extern s32 func_0011AB04(char *);
extern char *func_0011AFC8(char *, char *, s32);
extern char *func_0011A5D0(char *, char *);
extern s32 func_00498918(s32, s32);
extern s32 func_L00_007646F0(char *, s32, char *, f32);
extern s32 func_L00_00764198(Result *, s32);

/* The number of a text on this screen. */
static inline s32 tag(Self *self, s32 id) {
    return self->f240 | id;
}

/* Fills the results screen of a match: the music, the winner, the time, the headings of the columns and one row for
 * each player in the order of the places, with long names cut short. */
void func_L00_00745AC8(Self *const self) {
    func_L00_007454A0(self);
    self->f498 = 0;
    self->f490 = D_001E0D78.f8;
    if (D_001E0D78.f1C == -1 && D_001E0D78.f20 == -1) {
        func_L00_005FED90(0, 0, 0x400);
    } else {
        func_L00_005FED90(2, 2, 0x400);
    }
    if (D_001E0D78.f20 != -1) {
        func_0011D920(D_003D3B88, D_00221230, D_001E0D78.f410[D_001E0D78.f20], func_0045E038(0x2CF0));
    } else if (D_001E0D78.f1C != -1) {
        func_0011D920(D_003D3B88, func_0045E038(0x1B9F), func_L00_006F5728(D_001E0D78.f1C));
    } else {
        func_0011D920(D_003D3B88, D_00221238, func_0045E038(0x3477));
    }
    func_L00_00746378(self, -1);
    func_L00_0069D318(tag(self, 0x70), D_003D3B88);
    func_00504F68(tag(self, 0x70), 1);
    {
        s32 ms = D_001E0D78.f10;
        s32 min = ms / 60000;
        s32 sec = ms % 60000 / 1000;

        func_0011D920(D_003D3BC8, D_00221240, min, sec);
    }
    self->items[0]->vt->fE8(self->items[0], D_003D3BC8);
    func_L00_007463F8(self);
    {
        Pairs heads = {{{func_0045E038(0xF37), func_0045E038(0x2ED9)},
                        {func_0045E038(0x11C3), func_0045E038(0x1765)},
                        {0, 0},
                        {func_0045E038(0x2EDA), 0},
                        {func_0045E038(0x2EDB), 0}}};

        self->items[10]->vt->fE8(self->items[10], heads.p[self->f490].a);
        self->items[11]->vt->fE8(self->items[11], heads.p[self->f490].b);
        {
            char text[0x28];
            s32 ids[10] = {0x28, 0x27, 0x26, 0x25, 0x24, 0x23, 0x22, 0x21, 0x20, 0x1F};
            s32 row;

            func_0011A518(D_003D3C08, 0, 0x28);
            if (D_001E0D78.f8 == 3 && D_001E0D78.f18 != 0) {
                func_L00_007459C8();
            }
            for (row = 0; row < 10; row++) {
                s32 id = self->f468[row];
                char *name = self->f260[id];

                if (row < 10) {
                    if (func_0011AB04(name) != 0) {
                        char shown[0x50];
                        s32 length;
                        s32 width;
                        s32 fit;
                        f32 size;
                        char *dots;
                        char *wide;

                        func_L00_0069D408(tag(self, ids[row]), func_00498918(D_001E0D78.f500[id], 0));
                        func_00504F68(tag(self, ids[row]), 1);
                        func_0011A518(shown, 0, 0x50);
                        length = func_0011AB04(name);
                        dots = D_00221248;
                        wide = D_00221250;
                        if (length >= 2 && ((u8 *)name)[length - 2] == '~' && ((u8 *)name)[length - 1] == '2') {
                            dots = D_00221258;
                            wide = D_00221260;
                        }
                        width = func_L00_0069C148(tag(self, ids[row])) * 512.0f;
                        size = self->items[row * 5 + 12]->vt->f120(self->items[row * 5 + 12]);
                        fit = func_L00_007646F0(name, width * 0.95f, wide, size);
                        func_0011AFC8(shown, name, fit);
                        if (fit < length) {
                            func_0011A5D0(shown, dots);
                        }
                        self->items[row * 5 + 12]->vt->fE8(self->items[row * 5 + 12], shown);
                        func_0011D920(text, D_00221268, D_001E0D78.f6A4[id] - D_001E0D78.f6CC[id]);
                        self->items[row * 5 + 13]->vt->fE8(self->items[row * 5 + 13], text);
                        func_0011D920(text, D_00221268, D_001E0D78.f6B8[id]);
                        self->items[row * 5 + 14]->vt->fE8(self->items[row * 5 + 14], text);
                        switch (self->f490) {
                        case 0:
                            func_0011D920(text, D_00221268, D_001E0D78.f71C[id]);
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], text);
                            func_0011D920(text, D_00221268, func_L00_00764198(&D_001E0D78, id));
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], text);
                            break;
                        case 1:
                            func_0011D920(text, D_00221268, D_001E0D78.f744[id]);
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], text);
                            func_0011D920(text, D_00221268, D_001E0D78.f74E[id]);
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], text);
                            break;
                        case 2:
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], 0);
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], 0);
                            break;
                        case 3: {
                            s32 time = D_001E0D78.f758[id];
                            s32 min = time / 60;
                            s32 sec = time % 60;

                            if (min != 0 || sec != 0) {
                                sec += D_003D3C08[D_001E0D78.f500[id]];
                                D_003D3C08[D_001E0D78.f500[id]] = 0;
                            }
                            func_0011D920(text, D_00221270, min, sec);
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], text);
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], 0);
                            break;
                        }
                        case 4: {
                            s32 time = D_001E0D78.f780[id];

                            func_0011D920(text, D_00221270, time / 60, time % 60);
                            self->items[row * 5 + 15]->vt->fE8(self->items[row * 5 + 15], text);
                            self->items[row * 5 + 16]->vt->fE8(self->items[row * 5 + 16], 0);
                            break;
                        }
                        }
                    } else {
                        func_00504F68(tag(self, ids[row]), 0);
                    }
                }
            }
        }
    }
}
