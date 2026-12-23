#include "common.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x20];
    s32 (*x20)(Widget *, s32, s32);
    u8 pad24[0x44 - 0x24];
    u32 (*x44)(Widget *);
    u8 pad48[0xE8 - 0x48];
    void (*xE8)(Widget *, const char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct Menu {
    u8 pad0[0xB0];
    Widget *w[32];
    u8 pad130[0x230 - 0x130];
    s32 x230;
    u8 pad234[0x260 - 0x234];
    s32 x260;
    s32 x264;
    s32 x268;
    s32 *x26C;
    s32 *x270;
    s32 x274;
    s32 x278;
    u8 x27C;
    u8 x27D;
    u8 x27E;
    u8 x27F;
    s32 x280;
    u8 pad284[0xBAE4 - 0x284];
    char xBAE4[0x28];
    char xBB0C[10];
    char xBB16[10];
    char xBB20[0x20];
    char xBB40[10];
    u8 xBB4A;
    u8 padBB4B;
    s32 xBB4C;
    s32 xBB50;
    char xBB54[10][0x18];
    char xBC44[10][9];
    u8 padBC9E[2];
    s32 xBCA0[10];
} Menu;

typedef struct Item1 {
    u8 pad0[0x20];
    s32 x20;
    s32 x24;
    char name[1];
} Item1;

typedef struct Entry1 {
    s32 x0;
    s32 count;
    Item1 **items;
} Entry1;

typedef struct List {
    u8 x0;
    u8 pad1[3];
    s32 x4;
    u8 x8;
    u8 pad9[0x68 - 9];
    Entry1 x68[1];
} List;

typedef struct Item2 {
    u8 pad0[0x18];
    s32 x18;
    char name[1];
} Item2;

typedef struct Entry2 {
    s32 x0;
    s32 count;
    Item2 **items;
} Entry2;

typedef struct Shop {
    u8 pad0[0x4B8];
    u8 x4B8;
    u8 pad4B9[3];
    s32 x4BC;
    u8 x4C0;
    u8 pad4C1[0x4D0 - 0x4C1];
    Entry2 x4D0[1];
} Shop;

typedef struct Net {
    u8 pad0[0x3C];
    Shop *x3C;
    u8 pad40[0x50 - 0x40];
    List *x50;
} Net;

typedef struct Ui {
    u8 pad0[0xD8];
    void *xD8;
    u8 padDC[0x118 - 0xDC];
    s32 x118;
} Ui;

/* A one-byte string, so that copying the empty string moves one byte through the row's address. */
typedef struct Str1 { char c[1]; } Str1;

typedef struct Rec {
    u8 pad0[0x18];
    s32 x18;
    s32 x1C;
} Rec;

extern Ui *D_00220D14;
extern Net *D_002233A4;
extern char D_002216A0[];
extern char D_002216A8[];
extern char D_002216B0[];
extern char D_002216B8[];
extern char D_002216C0[];
extern char D_002216C8[];

extern void *func_0011A518(void *, s32, s32);
extern char *func_0011A9EC(char *, char *);
extern u32 func_0011D878(s8 *arg0, u32 arg1, s8 *arg2, ...);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern void func_00771C70(void *, s32, s32, s32);
extern s32 func_0077A740(void);
extern s32 func_0077A768(s32);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_0071B550(void *, s32);
extern void func_L00_0071BA48(void *, u32);
extern void func_L00_00750918(void *, s32, u8);
extern s32 func_L00_0075FE98(u8 *a0);
extern s32 func_L00_0075FEA8(const void *object);
extern void func_L00_00760110(u8 *a0);
extern void func_L00_00761588(void *, s32, s32, char **, char **, s32);
extern void func_L00_007619B0(void *, s32, s32, s32 *, s32, s32);
extern void func_L00_00761DE0(Menu *self, s32 alt, s32 first, s32 list);
extern s32 func_L00_00762030(Menu *m, s32 dir, s32 lo, s32 hi);
extern void func_L00_00762138(u8 *p, s32 flag, s32 a, s32 b, s32 c);
extern void func_L00_007647B0(s32);
extern s32 func_L00_0076B020(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern u8 *func_L00_0076C5E0(u8 *arg0, s32 arg1, s32 arg2);
extern u8 *func_L00_00772210(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_L00_00772348(u8 *arg0, s32 arg1);
extern s32 func_L00_00772630(void *, s32, s32, s32 *);
extern s32 func_L00_0077A790(u32 arg0, s32 arg1);
extern void func_L00_0077A800(u32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_L00_0077A868(u32 category, s32 index);

/* Accessors: they keep each pair of flag bytes as two separate tests. */
static inline s32 get27C(Menu *m) { return m->x27C; }
static inline s32 get27E(Menu *m) { return m->x27E; }

/* Handles one input on the menu screen and refreshes the widgets that show the selection. */
s32 func_L00_00760160(Menu *self, s32 key)
{
    s32 handled = 0;
    s32 oldA = self->x274;
    s32 oldB = self->x278;
    u8 oldMode = self->xBB4A;
    s32 oldCount = self->xBB4C;

    if (key == 5) {
        if (self->xBB4A != 0) {
            func_L00_007647B0(0xB1);
            self->xBB4A = 0;
            self->x230 = 0x16;
            self->x278 = 0;
            self->xBB4C = 0;
        } else if ((u32)(self->x230 - 0x16) < 10) {
            func_L00_00760110((u8 *)self);
        } else {
            handled = 1;
            D_00220D14->x118 = 0x2A;
        }
    }

    if ((u32)(self->x230 - 0xC) < 10) {
        if (key == 1 || key == 2) {
            func_L00_00762030(self, key, 0xC, 0x15);
        } else if (key == 4 || key == 7) {
            func_L00_007647B0(0xAF);
            self->x230 = 0x16;
        }
        handled = 1;
    } else if ((u32)(self->x230 - 0x16) < 10) {
        if ((key == 11 || key == 12) && self->xBB4A != 0) {
            self->x27E = 1;
            if (key == 11) {
                self->xBB4C -= 10;
            } else {
                self->xBB4C -= 100;
            }
            if (self->xBB4C < 0) {
                func_L00_007647B0(4);
                self->xBB4C = 0;
            } else {
                func_L00_007647B0(5);
            }
        } else if ((key == 14 || key == 15) && self->xBB4A != 0) {
            s32 top;

            self->x27E = 1;
            if (key == 14) {
                self->xBB4C += 10;
            } else {
                self->xBB4C += 100;
            }
            top = self->x280 - 9;
            if (top < self->xBB4C) {
                func_L00_007647B0(4);
                self->xBB4C = top;
            } else {
                func_L00_007647B0(5);
            }
        } else if (key == 1 || key == 2) {
            if (key == 1 && self->x230 == 0x16) {
                if (self->xBB4A != 0) {
                    self->x27E = 1;
                    if (--self->xBB4C < 0) {
                        func_L00_007647B0(4);
                        self->xBB4C = 0;
                    } else {
                        func_L00_007647B0(5);
                    }
                } else {
                    if (--self->x264 < 0) {
                        func_L00_007647B0(4);
                        self->x264 = 0;
                    } else {
                        func_L00_007647B0(5);
                    }
                }
            } else if (key == 2 && self->x230 == 0x1F) {
                if (self->xBB4A != 0) {
                    s32 max;

                    self->x27E = 1;
                    self->xBB4C++;
                    max = self->x280 - 9;
                    if (max < self->xBB4C) {
                        func_L00_007647B0(4);
                        self->xBB4C = max;
                    } else {
                        func_L00_007647B0(5);
                    }
                } else {
                    s32 last;

                    self->x264++;
                    last = func_0077A768(self->x274) - 10;
                    if (last < self->x264) {
                        func_L00_007647B0(4);
                        self->x264 = last;
                    } else {
                        func_L00_007647B0(5);
                    }
                }
            } else {
                func_L00_00762030(self, key, 0x16, 0x1F);
            }
        } else if (key == 3) {
            if (self->xBB4A == 0) {
                func_L00_00760110((u8 *)self);
            }
        } else if (key == 7) {
            if (self->xBB4A != 0) {
                if (self->x274 != 8) {
                    func_L00_00750918(D_00220D14->xD8, self->xBCA0[self->x230 - 0x16], 1);
                    D_00220D14->x118 = 0x1D;
                    return 1;
                }
            } else {
                func_L00_007647B0(0xB0);
                self->xBB4C = 0;
                self->xBB4A = 1;
                self->x230 = 0x16;
                self->x280 = 0;
            }
        }
        if (self->xBB4A == 0) {
            s32 row = self->x264 - 0x16;

            self->x278 = self->x230 + row;
        }
        handled = 1;
    }

    if (!handled) {
        handled = func_L00_0071B550(self, key);
    }

    if ((u32)(self->x230 - 0xC) < 10) {
        self->x274 = self->x230 - 0xC;
        self->w[10]->vt->xE8(self->w[10], (const char *)func_L00_005C9F50(0x3521));
        self->w[11]->vt->xE8(self->w[11], (const char *)func_L00_005C9F50(0x3522));
        self->w[3]->vt->x20(self->w[3], 1, 0);
        self->w[3]->vt->xE8(self->w[3], D_002216A0);
        self->w[5]->vt->x20(self->w[5], 1, 0);
        self->w[5]->vt->xE8(self->w[5], D_002216A0);
        self->w[7]->vt->x20(self->w[7], 1, 0);
        self->w[7]->vt->xE8(self->w[7], D_002216A0);
        self->w[9]->vt->x20(self->w[9], 1, 0);
        self->w[9]->vt->xE8(self->w[9], D_002216A0);
        self->w[2]->vt->x20(self->w[2], 1, 0);
        self->w[4]->vt->x20(self->w[4], 1, 0);
        self->w[6]->vt->x20(self->w[6], 1, 0);
        self->w[8]->vt->x20(self->w[8], 1, 0);
        func_L00_00762138((u8 *)self, 1, self->x260, 0xA, func_0077A740());
    }

    if ((u32)(self->x230 - 0x16) < 10) {
        List *list;
        s32 stats[100];
        char text[0x40];

        self->w[2]->vt->x20(self->w[2], 2, 0);
        self->w[4]->vt->x20(self->w[4], 2, 0);
        self->w[6]->vt->x20(self->w[6], 2, 0);
        self->w[8]->vt->x20(self->w[8], 2, 0);
        if (self->x274 < self->x268) {
            self->w[11]->vt->x20(self->w[11], 2, 0);
            self->w[11]->vt->xE8(self->w[11], (const char *)func_L00_005C9F50(self->x26C[self->x274]));
        }
        list = D_002233A4->x50;
        if (self->x274 != 8) {
            if (get27C(self) || self->x27D) {
                s32 row = self->x264 - 0x16;
                s32 sel = self->x230 + row;
                s32 idx = func_L00_0077A868(self->x274, sel);

                if (!self->x27D) {
                    if (!list->x8) {
                        self->x27C = 0;
                        self->x27D = 1;
                        func_00771C70(list, idx, 1, 1);
                    }
                } else if (!list->x8) {
                    s32 price = -1;
                    s32 level = -1;
                    s32 img = -1;
                    Rec *rec;
                    Entry1 *e;

                    self->x27D = 0;
                    if (func_L00_00772630(list, func_L00_0075FEA8(self), func_L00_0075FE98((u8 *)self), stats)) {
                        price = stats[idx];
                    }
                    rec = (Rec *)func_L00_00772210((u8 *)list, func_L00_0075FEA8(self), idx, 1);
                    if (rec != 0) {
                        level = rec->x1C;
                    }
                    e = 0;
                    if (list->x0 && list->x4 >= 0) {
                        e = &list->x68[list->x4];
                    }
                    if (e != 0 && e->count > 0) {
                        func_0011A9EC(self->xBB20, e->items[0]->name);
                        img = e->items[0]->x20;
                    }
                    if (level >= 0) {
                        func_0011D920((s8 *)self->xBB0C, (s8 *)D_002216A8, level);
                    } else {
                        self->xBB0C[0] = 0;
                    }
                    if (price >= 0) {
                        func_L00_0077A800(self->x274, sel, price, (s32)text);
                        func_0011D920((s8 *)self->xBB16, (s8 *)D_002216B0, text);
                    } else {
                        self->xBB16[0] = 0;
                    }
                    self->w[3]->vt->x20(self->w[3], 2, 0);
                    self->w[3]->vt->xE8(self->w[3], self->xBB0C);
                    self->w[5]->vt->x20(self->w[5], 2, 0);
                    self->w[5]->vt->xE8(self->w[5], self->xBB16);
                    func_L00_0077A800(self->x274, sel, img, (s32)text);
                    func_0011D920((s8 *)self->xBB40, (s8 *)D_002216B8, text);
                    self->w[7]->vt->x20(self->w[7], 2, 0);
                    self->w[7]->vt->xE8(self->w[7], self->xBB20);
                    self->w[9]->vt->x20(self->w[9], 2, 0);
                    self->w[9]->vt->xE8(self->w[9], self->xBB40);
                } else if (self->x27C) {
                    self->x27D = 0;
                }
            }
        } else {
            if (get27C(self) || self->x27D) {
                Shop *shop = D_002233A4->x3C;
                s32 row = self->x264 - 0x16;
                s32 sel = self->x230 + row;
                s32 idx = func_L00_0077A868(8, sel);

                if (!self->x27D) {
                    if (!shop->x4C0) {
                        self->x27C = 0;
                        self->x27D = 1;
                        func_L00_0076B020((u8 *)shop, idx, 1, 1);
                    }
                } else if (!shop->x4C0) {
                    s32 price = -1;
                    s32 level = -1;
                    s32 img = -1;
                    Rec *rec;
                    Entry2 *e;

                    self->x27D = 0;
                    if (func_L00_00772630(list, func_L00_0075FEA8(self), func_L00_0075FE98((u8 *)self), stats)) {
                        price = stats[idx];
                    }
                    rec = (Rec *)func_L00_0076C5E0((u8 *)shop, idx, 1);
                    if (rec != 0) {
                        level = rec->x18;
                    }
                    e = 0;
                    if (shop->x4B8 && shop->x4BC >= 0) {
                        e = &shop->x4D0[shop->x4BC];
                    }
                    if (e != 0 && e->count > 0) {
                        s32 stats2[100];

                        func_0011A9EC(self->xBB20, e->items[0]->name);
                        if (func_L00_00772630(list, e->items[0]->x18, func_L00_0075FE98((u8 *)self), stats2)) {
                            img = stats2[idx];
                        }
                    }
                    if (level >= 0) {
                        func_0011D920((s8 *)self->xBB0C, (s8 *)D_002216A8, level);
                    } else {
                        self->xBB0C[0] = 0;
                    }
                    if (price >= 0) {
                        func_L00_0077A800(self->x274, sel, price, (s32)text);
                        func_0011D920((s8 *)self->xBB16, (s8 *)D_002216B0, text);
                    } else {
                        self->xBB16[0] = 0;
                    }
                    self->w[3]->vt->x20(self->w[3], 2, 0);
                    self->w[3]->vt->xE8(self->w[3], self->xBB0C);
                    self->w[5]->vt->x20(self->w[5], 2, 0);
                    self->w[5]->vt->xE8(self->w[5], self->xBB16);
                    func_L00_0077A800(self->x274, sel, img, (s32)text);
                    func_0011D920((s8 *)self->xBB40, (s8 *)D_002216B8, text);
                    self->w[7]->vt->x20(self->w[7], 2, 0);
                    self->w[7]->vt->xE8(self->w[7], self->xBB20);
                    self->w[9]->vt->x20(self->w[9], 2, 0);
                    self->w[9]->vt->xE8(self->w[9], self->xBB40);
                } else if (self->x27C) {
                    self->x27D = 0;
                }
            }
        }
    }

    func_L00_007619B0(self, 1, self->x260, self->x26C, 0, self->x268);

    if (self->xBB4A == 0) {
        func_L00_00761DE0(self, 0, self->x264, self->x274);
        func_L00_00762138((u8 *)self, 0, self->x264, 0xA, func_0077A768(self->x274));
    } else {
        char *name;

        func_0011A518(self->xBAE4, 0, 0x28);
        name = (char *)func_L00_0077A790(self->x274, self->x278);
        func_0011D878((s8 *)self->xBAE4, 0x28, (s8 *)D_002216C0, func_L00_005C9F50(self->x270[self->x274]),
                      name != 0 ? name : D_002216A0);
        self->w[11]->vt->xE8(self->w[11], self->xBAE4);
        if ((get27E(self) || self->x27F) && !self->x27C) {
            char *names[10];
            char *vals[10];
            s32 lim = 11; /* row counts below this are taken as they are; 10 rows at most */

            if (self->x274 != 8) {
                List *list = D_002233A4->x50;
                s32 sel = self->x278;
                s32 idx = func_L00_0077A868(self->x274, sel);

                if (!self->x27F) {
                    if (!list->x8) {
                        self->x27E = 0;
                        self->x27F = 1;
                        self->xBB50 = self->xBB4C + 1;
                        func_00771C70(list, idx, 1, self->xBB4C + 1);
                    }
                } else if (!list->x8) {
                    Entry1 *e;
                    s32 n;
                    s32 i;
                    char text[0x40];

                    self->x27F = 0;
                    e = 0;
                    if (list->x0 && list->x4 >= 0) {
                        e = &list->x68[list->x4];
                    }
                    n = 10;
                    if (e->count < lim) {
                        n = e->count;
                    }
                    for (i = 0; i < n; i++) {
                        if (i < e->count) {
                            s32 price = e->items[i]->x20;
                            if (price > 999999) {
                                price = 999999;
                            }
                            func_L00_0077A800(self->x274, sel, price, (s32)text);
                            func_0011D878((s8 *)self->xBB54[i], 0x17, (s8 *)D_002216C8, i + self->xBB50,
                                          e->items[i]->name);
                            func_0011D878((s8 *)self->xBC44[i], 7, (s8 *)D_002216B0, text);
                            self->xBCA0[i] = e->items[i]->x24;
                        } else {
                            *(Str1 *)self->xBB54[i] = *(Str1 *)D_002216A0;
                            *(Str1 *)self->xBC44[i] = *(Str1 *)D_002216A0;
                        }
                        names[i] = self->xBB54[i];
                        vals[i] = self->xBC44[i];
                    }
                    func_L00_00761588(self, 0, 0, names, vals, n);
                }
                func_L00_00762138((u8 *)self, 0, self->xBB4C, 0xA, self->x280);
            } else {
                Shop *shop = D_002233A4->x3C;
                s32 idx = func_L00_0077A868(8, self->x278);

                if (!self->x27F) {
                    if (!shop->x4C0) {
                        self->x27E = 0;
                        self->x27F = 1;
                        self->xBB50 = self->xBB4C + 1;
                        func_L00_0076B020((u8 *)shop, idx, 1, self->xBB4C + 1);
                    }
                } else if (!shop->x4C0) {
                    Entry2 *e;
                    s32 n;
                    s32 i;

                    self->x27F = 0;
                    e = 0;
                    if (shop->x4B8 && shop->x4BC >= 0) {
                        e = &shop->x4D0[shop->x4BC];
                    }
                    n = 10;
                    n = 10;
                    if (e->count < lim) {
                        n = e->count;
                    }
                    for (i = 0; i < n; i++) {
                        if (i < e->count) {
                            func_0011D878((s8 *)self->xBB54[i], 0x17, (s8 *)D_002216C8, i + self->xBB50,
                                          e->items[i]->name);
                            func_0011D878((s8 *)self->xBC44[i], 7, (s8 *)D_002216A0);
                            self->xBCA0[i] = e->items[i]->x18;
                        } else {
                            *self->xBB54[i] = *D_002216A0;
                            *self->xBC44[i] = *D_002216A0;
                        }
                        names[i] = self->xBB54[i];
                        vals[i] = self->xBC44[i];
                    }
                    func_L00_00761588(self, 0, 0, names, vals, n);
                }
                func_L00_00762138((u8 *)self, 0, self->xBB4C, 0xA, self->x280);
            }
        }
    }

    if (self->x274 != oldA) {
        self->x27C = 0;
        self->x27D = 0;
        self->x27E = 0;
        self->x27F = 0;
        self->w[3]->vt->x20(self->w[3], 2, 0);
        self->w[3]->vt->xE8(self->w[3], D_002216A0);
        self->w[5]->vt->x20(self->w[5], 2, 0);
        self->w[5]->vt->xE8(self->w[5], D_002216A0);
        self->w[7]->vt->x20(self->w[7], 2, 0);
        self->w[7]->vt->xE8(self->w[7], D_002216A0);
        self->w[9]->vt->x20(self->w[9], 2, 0);
        self->w[9]->vt->xE8(self->w[9], D_002216A0);
    }
    if (self->x278 != oldB) {
        self->x27C = 1;
        self->w[3]->vt->x20(self->w[3], 2, 0);
        self->w[3]->vt->xE8(self->w[3], D_002216A0);
        self->w[5]->vt->x20(self->w[5], 2, 0);
        self->w[5]->vt->xE8(self->w[5], D_002216A0);
        self->w[7]->vt->x20(self->w[7], 2, 0);
        self->w[7]->vt->xE8(self->w[7], D_002216A0);
        self->w[9]->vt->x20(self->w[9], 2, 0);
        self->w[9]->vt->xE8(self->w[9], D_002216A0);
    }
    if ((self->xBB4A != 0 && self->xBB4A != oldMode) || oldCount != self->xBB4C) {
        if (self->xBB4A != oldMode) {
            List *cur = D_002233A4->x50;

            self->x280 = func_L00_00772348((u8 *)cur, func_L00_0075FE98((u8 *)self));
        }
        self->x27E = 1;
    }
    if (self->x230 != -1) {
        func_L00_0071BA48(self, self->w[self->x230]->vt->x44(self->w[self->x230]));
    } else {
        func_L00_0071BA48(self, 0xFFFFFFFF);
    }
    if ((u32)(self->x230 - 0xC) < 20) {
        self->w[self->x230]->vt->x20(self->w[self->x230], 5, 0);
    }
    return handled;
}
