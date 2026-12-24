#include "common.h"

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
    VObj *w[(0x230 - 0xB0) / 4];
    s32 x230;
    u8 pad234[0x240 - 0x234];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    u8 x260[0x6C5 - 0x260];
    u8 x6C5;
    u8 x6C6;
    u8 pad6C7[0x6D0 - 0x6C7];
    s32 x6D0[(0x9C8 - 0x6D0) / 4];
    s32 x9C8[(0xCC0 - 0x9C8) / 4];
    s32 xCC0[(0xFB8 - 0xCC0) / 4];
    s32 xFB8[(0x12B0 - 0xFB8) / 4];
    s32 x12B0[1];
} Self;

typedef struct {
    u8 pad0[0x260];
    s32 x260;
    s32 x264;
    s32 x268;
} Game;

typedef struct Ctx {
    u8 pad0[0xA4];
    Game *xA4;
    u8 padA8[0x118 - 0xA8];
    s32 x118;
} Ctx;

typedef struct {
    u8 pad0[0x263];
    u8 f263;
} Session;

typedef struct {
    const char *text[5];
} Names;

extern Session D_00172160;
extern Ctx *D_00220D14;
extern char D_00221088[];

extern void func_L00_007356C0(Self *);
extern void func_L00_00764958(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L00_007647B0(s32);
extern void func_L00_0071B8E8(Self *, s32, s32);
extern s32 func_L00_0071B550(Self *, s32);
extern void func_L00_00735F28(Self *);
extern s32 func_L00_0070BBE0(s32, s32, s32, s32);
extern const char *func_0045E038(s32);
extern void func_L00_0070CEB8(void *);
extern const char *func_L00_00764330(s32);
extern void func_L00_0071BA48(Self *, u32);

/* Tells a screen which game it shows. */
static __inline__ void open_game(Game *screen, s32 game, s32 other, s32 kind) {
    screen->x260 = game;
    screen->x264 = other;
    screen->x268 = kind;
}

/* Input of the game list screen: moves between the filters, the list and the buttons, joins or opens the chosen game and shows its details. */
s32 func_L00_00734E18(Self *self, s32 event) {
    Ctx *ctx = D_00220D14;
    s32 a, b, c, id;
    s32 result;
    s32 row;

    func_L00_007356C0(self);
    a = self->w[10]->vt->x90(self->w[10]);
    b = self->w[10]->vt->x8C(self->w[10]);
    c = self->w[10]->vt->x94(self->w[10]);
    id = self->x240;
    func_L00_00764958(a, b, c, id | 0x18, id | 0x19, id | 0x17, id | 0x16, id | 0x14);
    if (self->x230 == 10 && event == 3) {
        func_L00_007647B0(0x83);
        func_L00_0071B8E8(self, 9, 0);
        return 1;
    } else if (self->x230 == 9 && event == 4) {
        if (self->w[10]->vt->x94(self->w[10]) > 0) {
            func_L00_007647B0(0x82);
            func_L00_0071B8E8(self, 10, 0);
            return 1;
        }
        return 1;
    } else if (self->x230 == 4 && event == 1) {
        func_L00_007647B0(5);
        func_L00_0071B8E8(self, 9, 0);
        return 1;
    } else if (self->x230 == 9 && event == 2) {
        func_L00_007647B0(5);
        func_L00_0071B8E8(self, 4, 0);
        return 1;
    }
    result = func_L00_0071B550(self, event);
    if (result != 0) {
        self->w[11]->vt->xA4(self->w[11], self->w[10]->vt->xA8(self->w[10]));
    }
    func_L00_00735F28(self);
    if (result == 1) {
        return 1;
    }
    if (event == 5) {
        if (self->x230 == 0x10 || self->x230 == 0x11) {
            self->w[4]->vt->x20(self->w[4], 4, 0);
            self->w[5]->vt->x20(self->w[5], 4, 0);
            self->w[6]->vt->x20(self->w[6], 4, 0);
            self->w[7]->vt->x20(self->w[7], 4, 0);
            self->w[8]->vt->x20(self->w[8], 4, 0);
            self->w[9]->vt->x20(self->w[9], 4, 0);
            self->w[10]->vt->x20(self->w[10], 4, 0);
            self->w[16]->vt->x20(self->w[16], 3, 0);
            self->w[17]->vt->x20(self->w[17], 3, 0);
            func_L00_0071B8E8(self, 10, 0);
        } else {
            ctx->x118 = 0x2A;
            if (self->xA0 == 0x1B) {
                func_L00_007647B0(0x31);
            }
        }
        return 1;
    }
    if (event == 7) {
        if (self->x230 == 10) {
            self->w[4]->vt->x20(self->w[4], 2, 0);
            self->w[5]->vt->x20(self->w[5], 2, 0);
            self->w[6]->vt->x20(self->w[6], 2, 0);
            self->w[7]->vt->x20(self->w[7], 2, 0);
            self->w[8]->vt->x20(self->w[8], 2, 0);
            self->w[9]->vt->x20(self->w[9], 2, 0);
            self->w[10]->vt->x20(self->w[10], 2, 0);
            self->w[16]->vt->x20(self->w[16], 4, 0);
            if (self->x6C5 != 0) {
                self->w[17]->vt->x20(self->w[17], 3, 0);
            } else {
                self->w[17]->vt->x20(self->w[17], 4, 0);
            }
            func_L00_0071B8E8(self, 0x10, 0);
            func_L00_007647B0(0x85);
        } else if (self->x230 == 0x10) {
            s32 pick;

            func_L00_007647B0(0x89);
            pick = self->w[10]->vt->xA8(self->w[10]);
            if (pick >= 0) {
                s32 game = self->x6D0[pick];

                if (game >= 0) {
                    open_game(ctx->xA4, game, self->x9C8[pick], D_00172160.f263 != 0 ? 4 : 0);
                    func_L00_007647B0(0x33);
                    ctx->x118 = 0x10;
                    return 1;
                }
            }
        } else if (self->x230 == 0x11) {
            s32 pick;

            func_L00_007647B0(0x88);
            pick = self->w[10]->vt->xA8(self->w[10]);
            if (pick >= 0) {
                s32 game = self->x6D0[pick];
                s32 other = self->x9C8[pick];

                if (game == -1 || other == -1) {
                    return 1;
                }
                func_L00_0070BBE0(other, game, 0, 0);
                return 1;
            }
        } else if (self->x230 == 9) {
            const char *label[1];

            func_L00_007647B0(0x84);
            label[0] = func_0045E038(0x1008);
            label[0] = func_0045E038(0x1008);
            self->w[10]->vt->x80(self->w[10], 1, label);
            self->w[10]->vt->x20(self->w[10], 3, 0);
            self->w[11]->vt->x7C(self->w[11]);
            self->w[11]->vt->x20(self->w[11], 3, 0);
            func_L00_0070CEB8(self->x260);
            self->x6C5 = self->w[8]->vt->xA8(self->w[8]) == 1;
            self->x6C6 = 1;
        }
    }
    if (self->x230 == 10) {
        Names names;

        row = self->w[10]->vt->xA8(self->w[10]);
        self->w[11]->vt->x88(self->w[11], self->w[10]->vt->x90(self->w[10]));
        self->w[12]->vt->xE8(self->w[12], func_L00_00764330(self->xCC0[row]));
        names = (Names){ { func_0045E038(0x2EA1), func_0045E038(0x2EC7), func_0045E038(0x2EC8), func_0045E038(0x10E2), func_0045E038(0x2EA2) } };
        if (self->xFB8[row] == -1) {
            self->w[13]->vt->xE8(self->w[13], D_00221088);
        } else if (self->xFB8[row] == 0) {
            self->w[13]->vt->xE8(self->w[13], names.text[0]);
        } else if (self->xFB8[row] == 3) {
            self->w[13]->vt->xE8(self->w[13], names.text[1]);
        } else if (self->xFB8[row] == 4) {
            self->w[13]->vt->xE8(self->w[13], names.text[2]);
        } else if (self->xFB8[row] == 1) {
            self->w[13]->vt->xE8(self->w[13], names.text[3]);
        } else if (self->xFB8[row] == 2) {
            self->w[13]->vt->xE8(self->w[13], names.text[4]);
        }
        if (self->x12B0[row] == -1) {
            self->w[14]->vt->xE8(self->w[14], D_00221088);
            self->w[15]->vt->x20(self->w[15], 1, 0);
        } else {
            s32 rank = self->x12B0[row] + 0x7570;

            rank = rank > 0x7570 ? rank : 0x7571;
            self->w[15]->vt->x20(self->w[15], 2, 0);
            self->w[15]->vt->x110(self->w[15], rank);
        }
    } else if (self->x230 != 0x10 && self->x230 != 0x11) {
        self->w[12]->vt->xE8(self->w[12], D_00221088);
        self->w[13]->vt->xE8(self->w[13], D_00221088);
        self->w[14]->vt->xE8(self->w[14], D_00221088);
        self->w[15]->vt->x20(self->w[15], 1, 0);
    }
    if (self->x230 != -1) {
        func_L00_0071BA48(self, self->w[self->x230]->vt->x44(self->w[self->x230]));
    } else {
        func_L00_0071BA48(self, 0xFFFFFFFF);
    }
    return 0;
}
