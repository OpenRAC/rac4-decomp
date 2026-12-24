#include "common.h"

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
    VObj *xB8;
    VObj *xBC;
    VObj *xC0;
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
    VObj *x138;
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
    s32 x230;
    u8 pad234[0x240 - 0x234];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    char x260[0x40];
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
    s32 x118;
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

extern Ctx *D_00220D14;
extern u8 D_00220A60;
extern s32 D_00220A94;
extern s32 D_00220A98;
extern char D_00220F50[];
extern char D_00220F58[];
extern Session *D_002233A4;
extern Local D_003B1738[];

extern void *func_0011A518(void *, s32, s32);
extern char *func_0011A5D0(char *, const char *);
extern char *func_0011A9EC(char *, const char *);
extern s32 func_0011AB04(const char *);
extern char *func_0011AFC8(char *, const char *, s32);
extern s32 func_0045E038(s32);
extern void func_L00_0070B098(void);
extern void func_L00_0070E588(void);
extern s32 func_L00_0070E9C8(void);
extern s32 func_L00_00719A28(void *, s32, s32, s32, s32, s32, s32, f32);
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
extern void func_L00_0072E620(Self *);
extern void func_L00_0072EC88(Self *);
extern s32 func_L00_0073D940(s32);
extern void func_L00_0073D990(s32, s32, s32);
extern s32 func_L00_007644A8(s32);
extern s32 func_L00_007646F0(const char *, s32, const char *, f32);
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
    s32 owner = D_002233A4->player->id;

    flag.v = 0;
    if (owner != none) {
        flag.v = owner == D_003B1738[0].id;
    }
    return flag.v;
}

/* Lets the player type into a text; one means that a new text was entered. */
static inline s32 ask_text(Ctx *ctx, char *title, char *text, s32 start, s32 size, s32 a, s32 b, s32 last)
{
    return func_L00_00719B80(ctx, title, text, start, size, a, b, 0, last);
}

/* Runs the game set-up page for one input: refreshes its controls, edits the game's name, then leaves, accepts or opens the page the input asks for. */
s32 func_L00_0072C5C0(Self *self, s32 arg1)
{
    s32 result = 0;
    Ctx *g = D_00220D14;
    s32 a, b, c, t;
    VObj *w;
    s32 d;
    s32 i;

    a = self->x138->vt->x90(self->x138);
    b = self->x138->vt->x8C(self->x138);
    c = self->x138->vt->x94(self->x138);
    t = self->x240;
    func_L00_00764958(a, b, c, t | 0x18, t | 0x19, t | 0x17, t | 0x16, t | 0x14);

    if (self->xD0->vt->xA8(self->xD0) == 0) {
        self->x140->vt->x20(self->x140, 3, 0);
    } else {
        self->x140->vt->x20(self->x140, 4, 0);
    }
    if (self->xD0->x4 != 3) {
        self->x74C = self->xD0->vt->xA8(self->xD0) != 0;
    }
    if (self->xC0->vt->xA8(self->xC0) == func_L00_007644A8(0x29) || self->xC0->vt->xA8(self->xC0) == func_L00_007644A8(0x30)) {
        if (self->x230 == 8) {
            if (arg1 == 7 || arg1 == 3 || arg1 == 4) {
                result = 1;
            }
        }
    } else if (self->x138->vt->xA8(self->x138) == 5) {
        if (arg1 == 7 || arg1 == 3 || arg1 == 4) {
            if (self->x74C == 0) {
                for (i = 0; i < 4; i++) {
                    self->x748[i] = 1;
                }
            }
        }
    }

    if (self->x230 == 0x22 && arg1 == 7 && self->x138->vt->xA8(self->x138) == 0) {
        if (open_popup(D_00220D14) == NULL) {
            void *field = D_00220D14->x100;
            s32 saved = func_L00_0071AC10(field);
            s32 size = self->xB8->x128;
            s32 answer = ask_text(D_00220D14, self->xB8->x18, self->x260, 0, size, self->xB8->x49C, self->xB8->x49D, 1);

            func_L00_0071ABD8(field, saved);
            if (answer == 1) {
                char text[0x50];
                s32 length, width, fit;
                f32 scale;

                func_0011A9EC(self->x260, func_L00_0071AC50(field));
                func_0011A518(text, 0, sizeof(text));
                length = func_0011AB04(self->x260);
                width = self->xB8->vt->x11C(self->xB8, self->x240);
                scale = self->xB8->vt->x120(self->xB8);
                fit = func_L00_007646F0(self->x260, (s32)(width * 0.6f), D_00220F50, scale);
                func_0011AFC8(text, self->x260, fit);
                if (fit < length) {
                    func_0011A5D0(text, D_00220F58);
                }
                self->xB8->vt->xE8(self->xB8, text);
            }
        }
        result = 1;
    }

    if (self->xBC->vt->xA8(self->xBC) == 0) {
        if (self->xF8->vt->xA8(self->xF8) == 1) {
            self->xE8->vt->x24(self->xE8, 3, 0);
            self->xE4->vt->x24(self->xE4, 0, 0);
            self->xEC->vt->x24(self->xEC, 0, 0);
        } else if (self->xF8->vt->xA8(self->xF8) == 2) {
            self->xE8->vt->x24(self->xE8, 3, 0);
            self->xE4->vt->x24(self->xE4, 3, 0);
            self->xEC->vt->x24(self->xEC, 3, 0);
        } else {
            self->xE8->vt->x24(self->xE8, 0, 0);
            self->xE4->vt->x24(self->xE4, 0, 0);
            self->xEC->vt->x24(self->xEC, 0, 0);
        }
    }

    if (result == 0) {
        result = func_L00_0071B550(self, arg1);
    }

    w = NULL;
    d = 0;
    if (self->xBC->vt->xA8(self->xBC) == 0) {
        w = self->xE8;
        d = 0x46;
    } else if (self->xBC->vt->xA8(self->xBC) == 1) {
        w = self->x118;
        d = 0x3C;
    } else if (self->xBC->vt->xA8(self->xBC) == 2) {
        w = self->x12C;
        d = 0xA;
    } else if (self->xBC->vt->xA8(self->xBC) == 3) {
        w = self->x108;
        d = 3;
    } else if (self->xBC->vt->xA8(self->xBC) == 4) {
        w = self->xFC;
        d = 0xA;
    }

    if (w != NULL) {
        if (self->xC8->vt->xDC(self->xC8) != 0) {
            if (self->xC8->vt->xD8(self->xC8) == 0 && w->vt->xD8(w) == 0) {
                w->vt->xD4(w, d);
            }
        } else if (w->vt->xDC(w) != 0) {
            if (w->vt->xD8(w) == 0 && self->xC8->vt->xD8(self->xC8) == 0) {
                self->xC8->vt->xD4(self->xC8, 0x14);
            }
        } else if (self->xC8->vt->xD8(self->xC8) == 0 && w->vt->xD8(w) == 0) {
            self->xC8->vt->xD4(self->xC8, 0x14);
        }
    }

    if (self->xBC->vt->xA8(self->xBC) == 4) {
        if (self->x100->vt->xC0(self->x100) != 0) {
            if (self->x100->vt->xA8(self->x100) == 1) {
                self->xFC->vt->xD4(self->xFC, 0);
            }
        } else if (self->xFC->vt->xD8(self->xFC) != 0) {
            self->x100->vt->xA4(self->x100, 0);
        }
    }

    if (self->xBC->vt->xC0(self->xBC) != 0) {
        func_L00_0072E620(self);
    }
    if (self->xC0->vt->xC0(self->xC0) != 0) {
        func_L00_0072EC88(self);
    }
    func_L00_0072D140(self);

    if (arg1 == 5) {
        s32 none = -1;
        s32 leave = 1;

        if (is_valid(D_003B1738[0].id) && is_owner(none)) {
            if (func_L00_0070E9C8() != 0) {
                D_00220D14->x118 = 0x1C;
                leave = 0;
            } else {
                s32 title = func_0045E038(0x3105);

                func_L00_00719A28(g, title, func_0045E038(0x3639), 4, (s32)func_L00_00719EE8, 0, 0, 0.6f);
                func_L00_0070E588();
            }
        }
        if (D_00220A60 != 0) {
            s32 title = func_0045E038(0x3422);

            if (func_L00_00719A28(g, title, func_0045E038(0x3423), 3, 0, 0, 0, 0.6f) == 2) {
                leave = 0;
            } else {
                func_L00_0070B098();
            }
        }
        if (leave) {
            D_00220D14->x118 = 0x2A;
            if (self->xA0 == 0x1B) {
                func_L00_007647B0(0x2E);
            }
            if (self->x2A0 != 0) {
                s32 k;

                for (k = 0; k < self->x708; k++) {
                    func_L00_0073D940(self->x70C[k]);
                }
            }
        }
        result = 1;
    } else if (arg1 == 7 && self->x230 == 0x23) {
        func_L00_007647B0(0x53);
        func_L00_00719E70(D_00220D14, self->x734, 0);
    } else if (arg1 == 7 && self->x230 == 0x24) {
        s32 buf[4];
        s32 *p = func_L00_00764E48(self->xC0->vt->xA8(self->xC0));
        s32 j, j2;

        for (j = 0; j < 4; j++) {
            if (p[j] == 0) {
                buf[j] = -1;
            } else {
                buf[j] = self->x748[j] == 1;
            }
        }
        func_L00_007647B0(0x54);
        func_L00_00719DF8(D_00220D14, buf, 0);
        for (j2 = 0; j2 < 4; j2++) {
            if (buf[j2] != -1) {
                self->x748[j2] = buf[j2] == 1;
            }
        }
    } else if (arg1 == 6 || (arg1 == 7 && self->x230 == 0x25)) {
        func_L00_007647B0(0x2F);
        if (func_L00_0072D1E0(self) != 0) {
            s32 first = D_00220A94;
            s32 second = D_00220A98;

            if (self->x2A0 != 0) {
                s32 k;

                for (k = 0; k < self->x708; k++) {
                    func_L00_0073D990(self->x70C[k], first, second);
                }
            }
            result = 1;
        }
    }

    if (self->x230 != -1) {
        func_L00_0071BA48(self, self->xB0[self->x230]->vt->x44(self->xB0[self->x230]));
    } else {
        func_L00_0071BA48(self, 0xFFFFFFFF);
    }
    return result;
}
