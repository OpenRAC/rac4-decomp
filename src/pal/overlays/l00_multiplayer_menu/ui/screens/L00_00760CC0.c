#include "common.h"
#include "names/pal/core.h"

typedef struct Item Item;

typedef struct VTable {
    u8 _p0[0xE8];
    void (*fE8)(Item *, void *);
} VTable;

struct Item {
    u8 _p0[0x58];
    VTable *vt;
};

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x60];
    u8 _p230[0x261 - 0x230];
    u8 x261;
    u8 x262;
    u8 x263;
    s32 x264;
    u8 _p268[0x298 - 0x268];
    u8 x298;
    u8 x299;
} Self;

typedef struct Rec {
    s32 x0[6];
    s32 x18;
    u8 _p1C[0x134 - 0x1C];
    char name[0x1A0 - 0x134];
} Rec;

typedef struct Prof {
    u8 _p0[0x124];
    s32 x124;
    u8 _p128[0x250 - 0x128];
    u8 x250;
    u8 _p251[0x2E0 - 0x251];
    Rec x2E0;
    u8 _p480[0x490 - 0x480];
    u8 x490[8];
    char x498[0x10];
} Prof;

typedef struct Flag {
    u8 _p0[0x30];
    u8 x30;
} Flag;

typedef struct Net {
    u8 _p0[0x3C];
    Flag *x3C;
    u8 _p40[8];
    u8 *x48;
} Net;

extern u8 *D_L00_0021E070;
extern Prof D_001721E0;
extern Net *D_002234A4;
extern char D_0017237C[];
extern char D_002216E0[];

extern void func_L00_00710188(void *);
extern void func_L00_007106E0(void *, void *);
extern void func_L00_007107B0(void *, void *);
extern s32 func_L00_00710230(s32);
extern s32 func_L00_00710358(void *, s32);
extern void func_L00_00710200(void *, s32);
extern u8 *func_L00_00774558(u8 *, s32);
extern void func_0015B680(void *);
extern void *libc_strncpy(void *, const void *, unsigned int);
extern s32 libc_strlen(char *);
extern char *libc_strcpy(void *, void *);
extern void func_L00_005C2988(s32, s32, s32);
extern void *func_L00_00769340(s32);
extern void *func_L00_00769B90(s32);

/* Refreshes the lobby's game info from the host's game settings: map, mode, the team and option
   flags and the game name. Blanks the three texts when the settings are not available. */
void func_L00_00760CC0(Self *s) {
    u8 buf[0x470];
    u8 name[0x10];
    char text[0x20];
    Rec *p;
    s32 ok;
    s32 v;
    u8 *e;

    if (s->x261 == 0 && D_L00_0021E070 == 0) {
        return;
    }
    func_L00_00710188(buf);
    ok = 0;
    if (D_001721E0.x250 == 0) {
        s->x261 = 1;
        p = (Rec *)func_L00_00774558(D_002234A4->x48, D_001721E0.x124);
        if (p != 0 && p->x18 == 0) {
            D_001721E0.x2E0 = *p;
            if (D_001721E0.x250 == 0) {
                func_0015B680(&D_001721E0.x2E0);
            }
            libc_strncpy(name, p->name, 0x10);
            ok = 1;
            name[15] = 0;
            func_L00_007106E0(buf, p);
        }
        s->x261 = 0;
    } else {
        func_L00_007107B0(buf, D_001721E0.x490);
        ok = 1;
        libc_strncpy(name, D_001721E0.x498, 0x10);
        name[15] = 0;
    }
    if (ok) {
        v = func_L00_00710358(buf, func_L00_00710230(3));
        s->items[3]->vt->fE8(s->items[3], func_L00_00769340(v));
        v = func_L00_00710358(buf, func_L00_00710230(5));
        s->x264 = v;
        s->items[4]->vt->fE8(s->items[4], func_L00_00769B90(v));
        s->x298 = func_L00_00710358(buf, func_L00_00710230(0x3A)) == 1;
        if (s->x298 && D_002234A4->x3C->x30 != 0) {
            s->x299 = 1;
        }
        if (func_L00_00710358(buf, func_L00_00710230(0x36)) != 0) {
            s->x263 = 1;
        }
        for (e = name + (libc_strlen((char *)name) - 1); name < e && *e == ' '; e--) {
        }
        e[1] = 0;
        func_L00_005C2988((s32)text, (s32)name, libc_strlen((char *)name));
        s->items[2]->vt->fE8(s->items[2], text);
        libc_strcpy(D_0017237C, name);
        s->x262 = 1;
    } else {
        s->items[2]->vt->fE8(s->items[2], D_002216E0);
        s->items[3]->vt->fE8(s->items[3], D_002216E0);
        s->items[4]->vt->fE8(s->items[4], D_002216E0);
    }
    func_L00_00710200(buf, 2);
}
