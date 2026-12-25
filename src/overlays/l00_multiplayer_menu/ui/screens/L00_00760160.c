#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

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

extern Ui *mp_menu_manager;
extern Net *mp_session;
extern char mp_menu_empty_text[];
extern char D_002216A8[];
extern char D_002216B0[];
extern char D_002216B8[];
extern char D_002216C0[];
extern char D_002216C8[];

extern void *libc_memset(void *, s32, s32);
extern char *libc_strcpy(char *, char *);
extern u32 libc_snprintf(s8 *arg0, u32 arg1, s8 *arg2, ...);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_00771C70(void *, s32, s32, s32);
extern s32 func_0077A740(void);
extern s32 func_0077A768(s32);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_0071B550(void *, s32);
extern void func_L00_0071BA48(void *, u32);
extern void mp_player_details_set_player(void *, s32, u8);
extern s32 func_L00_0075FE98(u8 *a0);
extern s32 func_L00_0075FEA8(const void *object);
extern void func_L00_00760110(u8 *a0);
extern void mp_menu_rows_set_strings(void *, s32, s32, char **, char **, s32);
extern void mp_menu_rows_set_text_ids(void *, s32, s32, s32 *, s32, s32);
extern void func_L00_00761DE0(Menu *self, s32 alt, s32 first, s32 list);
extern s32 mp_menu_move_cursor(Menu *m, s32 dir, s32 lo, s32 hi);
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
s32 func_L00_00760160(Menu *menu, s32 key)
{
    s32 used = 0;
    s32 old_category = menu->x274;
    s32 old_row = menu->x278;
    u8 old_list_mode = menu->xBB4A;
    s32 old_offset = menu->xBB4C;

    if (key == 5) {
        if (menu->xBB4A != 0) {
            func_L00_007647B0(0xB1);
            menu->xBB4A = 0;
            menu->x230 = 0x16;
            menu->x278 = 0;
            menu->xBB4C = 0;
        } else if ((u32)(menu->x230 - 0x16) < 10) {
            func_L00_00760110((u8 *)menu);
        } else {
            used = 1;
            mp_menu_manager->x118 = 0x2A;
        }
    }

    if ((u32)(menu->x230 - 0xC) < 10) {
        if (key == 1 || key == 2) {
            mp_menu_move_cursor(menu, key, 0xC, 0x15);
        } else if (key == 4 || key == 7) {
            func_L00_007647B0(0xAF);
            menu->x230 = 0x16;
        }
        used = 1;
    } else if ((u32)(menu->x230 - 0x16) < 10) {
        if ((key == 11 || key == 12) && menu->xBB4A != 0) {
            menu->x27E = 1;
            if (key == 11) {
                menu->xBB4C -= 10;
            } else {
                menu->xBB4C -= 100;
            }
            if (menu->xBB4C < 0) {
                func_L00_007647B0(4);
                menu->xBB4C = 0;
            } else {
                func_L00_007647B0(5);
            }
        } else if ((key == 14 || key == 15) && menu->xBB4A != 0) {
            s32 top;

            menu->x27E = 1;
            if (key == 14) {
                menu->xBB4C += 10;
            } else {
                menu->xBB4C += 100;
            }
            top = menu->x280 - 9;
            if (top < menu->xBB4C) {
                func_L00_007647B0(4);
                menu->xBB4C = top;
            } else {
                func_L00_007647B0(5);
            }
        } else if (key == 1 || key == 2) {
            if (key == 1 && menu->x230 == 0x16) {
                if (menu->xBB4A != 0) {
                    menu->x27E = 1;
                    if (--menu->xBB4C < 0) {
                        func_L00_007647B0(4);
                        menu->xBB4C = 0;
                    } else {
                        func_L00_007647B0(5);
                    }
                } else {
                    if (--menu->x264 < 0) {
                        func_L00_007647B0(4);
                        menu->x264 = 0;
                    } else {
                        func_L00_007647B0(5);
                    }
                }
            } else if (key == 2 && menu->x230 == 0x1F) {
                if (menu->xBB4A != 0) {
                    s32 max;

                    menu->x27E = 1;
                    menu->xBB4C++;
                    max = menu->x280 - 9;
                    if (max < menu->xBB4C) {
                        func_L00_007647B0(4);
                        menu->xBB4C = max;
                    } else {
                        func_L00_007647B0(5);
                    }
                } else {
                    s32 last;

                    menu->x264++;
                    last = func_0077A768(menu->x274) - 10;
                    if (last < menu->x264) {
                        func_L00_007647B0(4);
                        menu->x264 = last;
                    } else {
                        func_L00_007647B0(5);
                    }
                }
            } else {
                mp_menu_move_cursor(menu, key, 0x16, 0x1F);
            }
        } else if (key == 3) {
            if (menu->xBB4A == 0) {
                func_L00_00760110((u8 *)menu);
            }
        } else if (key == 7) {
            if (menu->xBB4A != 0) {
                if (menu->x274 != 8) {
                    mp_player_details_set_player(mp_menu_manager->xD8, menu->xBCA0[menu->x230 - 0x16], 1);
                    mp_menu_manager->x118 = 0x1D;
                    return 1;
                }
            } else {
                func_L00_007647B0(0xB0);
                menu->xBB4C = 0;
                menu->xBB4A = 1;
                menu->x230 = 0x16;
                menu->x280 = 0;
            }
        }
        if (menu->xBB4A == 0) {
            s32 row = menu->x264 - 0x16;

            menu->x278 = menu->x230 + row;
        }
        used = 1;
    }

    if (!used) {
        used = func_L00_0071B550(menu, key);
    }

    if ((u32)(menu->x230 - 0xC) < 10) {
        menu->x274 = menu->x230 - 0xC;
        menu->w[10]->vt->xE8(menu->w[10], (const char *)func_L00_005C9F50(0x3521));
        menu->w[11]->vt->xE8(menu->w[11], (const char *)func_L00_005C9F50(0x3522));
        menu->w[3]->vt->x20(menu->w[3], 1, 0);
        menu->w[3]->vt->xE8(menu->w[3], mp_menu_empty_text);
        menu->w[5]->vt->x20(menu->w[5], 1, 0);
        menu->w[5]->vt->xE8(menu->w[5], mp_menu_empty_text);
        menu->w[7]->vt->x20(menu->w[7], 1, 0);
        menu->w[7]->vt->xE8(menu->w[7], mp_menu_empty_text);
        menu->w[9]->vt->x20(menu->w[9], 1, 0);
        menu->w[9]->vt->xE8(menu->w[9], mp_menu_empty_text);
        menu->w[2]->vt->x20(menu->w[2], 1, 0);
        menu->w[4]->vt->x20(menu->w[4], 1, 0);
        menu->w[6]->vt->x20(menu->w[6], 1, 0);
        menu->w[8]->vt->x20(menu->w[8], 1, 0);
        func_L00_00762138((u8 *)menu, 1, menu->x260, 0xA, func_0077A740());
    }

    if ((u32)(menu->x230 - 0x16) < 10) {
        List *list;
        s32 stats[100];
        char text[0x40];

        menu->w[2]->vt->x20(menu->w[2], 2, 0);
        menu->w[4]->vt->x20(menu->w[4], 2, 0);
        menu->w[6]->vt->x20(menu->w[6], 2, 0);
        menu->w[8]->vt->x20(menu->w[8], 2, 0);
        if (menu->x274 < menu->x268) {
            menu->w[11]->vt->x20(menu->w[11], 2, 0);
            menu->w[11]->vt->xE8(menu->w[11], (const char *)func_L00_005C9F50(menu->x26C[menu->x274]));
        }
        list = mp_session->x50;
        if (menu->x274 != 8) {
            if (get27C(menu) || menu->x27D) {
                s32 row = menu->x264 - 0x16;
                s32 sel = menu->x230 + row;
                s32 idx = func_L00_0077A868(menu->x274, sel);

                if (!menu->x27D) {
                    if (!list->x8) {
                        menu->x27C = 0;
                        menu->x27D = 1;
                        func_00771C70(list, idx, 1, 1);
                    }
                } else if (!list->x8) {
                    s32 price = -1;
                    s32 level = -1;
                    s32 img = -1;
                    Rec *rec;
                    Entry1 *e;

                    menu->x27D = 0;
                    if (func_L00_00772630(list, func_L00_0075FEA8(menu), func_L00_0075FE98((u8 *)menu), stats)) {
                        price = stats[idx];
                    }
                    rec = (Rec *)func_L00_00772210((u8 *)list, func_L00_0075FEA8(menu), idx, 1);
                    if (rec != 0) {
                        level = rec->x1C;
                    }
                    e = 0;
                    if (list->x0 && list->x4 >= 0) {
                        e = &list->x68[list->x4];
                    }
                    if (e != 0 && e->count > 0) {
                        libc_strcpy(menu->xBB20, e->items[0]->name);
                        img = e->items[0]->x20;
                    }
                    if (level >= 0) {
                        libc_sprintf((s8 *)menu->xBB0C, (s8 *)D_002216A8, level);
                    } else {
                        menu->xBB0C[0] = 0;
                    }
                    if (price >= 0) {
                        func_L00_0077A800(menu->x274, sel, price, (s32)text);
                        libc_sprintf((s8 *)menu->xBB16, (s8 *)D_002216B0, text);
                    } else {
                        menu->xBB16[0] = 0;
                    }
                    menu->w[3]->vt->x20(menu->w[3], 2, 0);
                    menu->w[3]->vt->xE8(menu->w[3], menu->xBB0C);
                    menu->w[5]->vt->x20(menu->w[5], 2, 0);
                    menu->w[5]->vt->xE8(menu->w[5], menu->xBB16);
                    func_L00_0077A800(menu->x274, sel, img, (s32)text);
                    libc_sprintf((s8 *)menu->xBB40, (s8 *)D_002216B8, text);
                    menu->w[7]->vt->x20(menu->w[7], 2, 0);
                    menu->w[7]->vt->xE8(menu->w[7], menu->xBB20);
                    menu->w[9]->vt->x20(menu->w[9], 2, 0);
                    menu->w[9]->vt->xE8(menu->w[9], menu->xBB40);
                } else if (menu->x27C) {
                    menu->x27D = 0;
                }
            }
        } else {
            if (get27C(menu) || menu->x27D) {
                Shop *shop = mp_session->x3C;
                s32 row = menu->x264 - 0x16;
                s32 sel = menu->x230 + row;
                s32 idx = func_L00_0077A868(8, sel);

                if (!menu->x27D) {
                    if (!shop->x4C0) {
                        menu->x27C = 0;
                        menu->x27D = 1;
                        func_L00_0076B020((u8 *)shop, idx, 1, 1);
                    }
                } else if (!shop->x4C0) {
                    s32 price = -1;
                    s32 level = -1;
                    s32 img = -1;
                    Rec *rec;
                    Entry2 *e;

                    menu->x27D = 0;
                    if (func_L00_00772630(list, func_L00_0075FEA8(menu), func_L00_0075FE98((u8 *)menu), stats)) {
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

                        libc_strcpy(menu->xBB20, e->items[0]->name);
                        if (func_L00_00772630(list, e->items[0]->x18, func_L00_0075FE98((u8 *)menu), stats2)) {
                            img = stats2[idx];
                        }
                    }
                    if (level >= 0) {
                        libc_sprintf((s8 *)menu->xBB0C, (s8 *)D_002216A8, level);
                    } else {
                        menu->xBB0C[0] = 0;
                    }
                    if (price >= 0) {
                        func_L00_0077A800(menu->x274, sel, price, (s32)text);
                        libc_sprintf((s8 *)menu->xBB16, (s8 *)D_002216B0, text);
                    } else {
                        menu->xBB16[0] = 0;
                    }
                    menu->w[3]->vt->x20(menu->w[3], 2, 0);
                    menu->w[3]->vt->xE8(menu->w[3], menu->xBB0C);
                    menu->w[5]->vt->x20(menu->w[5], 2, 0);
                    menu->w[5]->vt->xE8(menu->w[5], menu->xBB16);
                    func_L00_0077A800(menu->x274, sel, img, (s32)text);
                    libc_sprintf((s8 *)menu->xBB40, (s8 *)D_002216B8, text);
                    menu->w[7]->vt->x20(menu->w[7], 2, 0);
                    menu->w[7]->vt->xE8(menu->w[7], menu->xBB20);
                    menu->w[9]->vt->x20(menu->w[9], 2, 0);
                    menu->w[9]->vt->xE8(menu->w[9], menu->xBB40);
                } else if (menu->x27C) {
                    menu->x27D = 0;
                }
            }
        }
    }

    mp_menu_rows_set_text_ids(menu, 1, menu->x260, menu->x26C, 0, menu->x268);

    if (menu->xBB4A == 0) {
        func_L00_00761DE0(menu, 0, menu->x264, menu->x274);
        func_L00_00762138((u8 *)menu, 0, menu->x264, 0xA, func_0077A768(menu->x274));
    } else {
        char *name;

        libc_memset(menu->xBAE4, 0, 0x28);
        name = (char *)func_L00_0077A790(menu->x274, menu->x278);
        libc_snprintf((s8 *)menu->xBAE4, 0x28, (s8 *)D_002216C0, func_L00_005C9F50(menu->x270[menu->x274]),
                      name != 0 ? name : mp_menu_empty_text);
        menu->w[11]->vt->xE8(menu->w[11], menu->xBAE4);
        if ((get27E(menu) || menu->x27F) && !menu->x27C) {
            char *names[10];
            char *vals[10];
            s32 lim = 11; /* row counts below this are taken as they are; 10 rows at most */

            if (menu->x274 != 8) {
                List *list = mp_session->x50;
                s32 sel = menu->x278;
                s32 idx = func_L00_0077A868(menu->x274, sel);

                if (!menu->x27F) {
                    if (!list->x8) {
                        menu->x27E = 0;
                        menu->x27F = 1;
                        menu->xBB50 = menu->xBB4C + 1;
                        func_00771C70(list, idx, 1, menu->xBB4C + 1);
                    }
                } else if (!list->x8) {
                    Entry1 *e;
                    s32 n;
                    s32 i;
                    char text[0x40];

                    menu->x27F = 0;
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
                            func_L00_0077A800(menu->x274, sel, price, (s32)text);
                            libc_snprintf((s8 *)menu->xBB54[i], 0x17, (s8 *)D_002216C8, i + menu->xBB50,
                                          e->items[i]->name);
                            libc_snprintf((s8 *)menu->xBC44[i], 7, (s8 *)D_002216B0, text);
                            menu->xBCA0[i] = e->items[i]->x24;
                        } else {
                            *(Str1 *)menu->xBB54[i] = *(Str1 *)mp_menu_empty_text;
                            *(Str1 *)menu->xBC44[i] = *(Str1 *)mp_menu_empty_text;
                        }
                        names[i] = menu->xBB54[i];
                        vals[i] = menu->xBC44[i];
                    }
                    mp_menu_rows_set_strings(menu, 0, 0, names, vals, n);
                }
                func_L00_00762138((u8 *)menu, 0, menu->xBB4C, 0xA, menu->x280);
            } else {
                Shop *shop = mp_session->x3C;
                s32 idx = func_L00_0077A868(8, menu->x278);

                if (!menu->x27F) {
                    if (!shop->x4C0) {
                        menu->x27E = 0;
                        menu->x27F = 1;
                        menu->xBB50 = menu->xBB4C + 1;
                        func_L00_0076B020((u8 *)shop, idx, 1, menu->xBB4C + 1);
                    }
                } else if (!shop->x4C0) {
                    Entry2 *e;
                    s32 n;
                    s32 i;

                    menu->x27F = 0;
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
                            libc_snprintf((s8 *)menu->xBB54[i], 0x17, (s8 *)D_002216C8, i + menu->xBB50,
                                          e->items[i]->name);
                            libc_snprintf((s8 *)menu->xBC44[i], 7, (s8 *)mp_menu_empty_text);
                            menu->xBCA0[i] = e->items[i]->x18;
                        } else {
                            *menu->xBB54[i] = *mp_menu_empty_text;
                            *menu->xBC44[i] = *mp_menu_empty_text;
                        }
                        names[i] = menu->xBB54[i];
                        vals[i] = menu->xBC44[i];
                    }
                    mp_menu_rows_set_strings(menu, 0, 0, names, vals, n);
                }
                func_L00_00762138((u8 *)menu, 0, menu->xBB4C, 0xA, menu->x280);
            }
        }
    }

    if (menu->x274 != old_category) {
        menu->x27C = 0;
        menu->x27D = 0;
        menu->x27E = 0;
        menu->x27F = 0;
        menu->w[3]->vt->x20(menu->w[3], 2, 0);
        menu->w[3]->vt->xE8(menu->w[3], mp_menu_empty_text);
        menu->w[5]->vt->x20(menu->w[5], 2, 0);
        menu->w[5]->vt->xE8(menu->w[5], mp_menu_empty_text);
        menu->w[7]->vt->x20(menu->w[7], 2, 0);
        menu->w[7]->vt->xE8(menu->w[7], mp_menu_empty_text);
        menu->w[9]->vt->x20(menu->w[9], 2, 0);
        menu->w[9]->vt->xE8(menu->w[9], mp_menu_empty_text);
    }
    if (menu->x278 != old_row) {
        menu->x27C = 1;
        menu->w[3]->vt->x20(menu->w[3], 2, 0);
        menu->w[3]->vt->xE8(menu->w[3], mp_menu_empty_text);
        menu->w[5]->vt->x20(menu->w[5], 2, 0);
        menu->w[5]->vt->xE8(menu->w[5], mp_menu_empty_text);
        menu->w[7]->vt->x20(menu->w[7], 2, 0);
        menu->w[7]->vt->xE8(menu->w[7], mp_menu_empty_text);
        menu->w[9]->vt->x20(menu->w[9], 2, 0);
        menu->w[9]->vt->xE8(menu->w[9], mp_menu_empty_text);
    }
    if ((menu->xBB4A != 0 && menu->xBB4A != old_list_mode) || old_offset != menu->xBB4C) {
        if (menu->xBB4A != old_list_mode) {
            List *cur = mp_session->x50;

            menu->x280 = func_L00_00772348((u8 *)cur, func_L00_0075FE98((u8 *)menu));
        }
        menu->x27E = 1;
    }
    if (menu->x230 != -1) {
        func_L00_0071BA48(menu, menu->w[menu->x230]->vt->x44(menu->w[menu->x230]));
    } else {
        func_L00_0071BA48(menu, 0xFFFFFFFF);
    }
    if ((u32)(menu->x230 - 0xC) < 20) {
        menu->w[menu->x230]->vt->x20(menu->w[menu->x230], 5, 0);
    }
    return used;
}
