#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*x28)(VObj *, char *);
    u8 pad2C[0x48 - 0x2C];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    u8 pad58[0x80 - 0x58];
    s32 (*x80)(VObj *, s32, const char **);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(VObj *, s32);
    u8 padA4[0xE8 - 0xA4];
    void (*xE8)(VObj *, const u8 *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

/* The part that every menu screen starts with. */
typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    VObj *xB4;
    u8 padB8[0xBC - 0xB8];
    VObj *xBC;
    VObj *xC0;
    u8 padC4[0xC8 - 0xC4];
    VObj *xC8[4];
    VObj *xD8;
    VObj *xDC;
    VObj *xE0;
    u8 padE4[0xF4 - 0xE4];
    VObj *xF4;
    u8 padF8[0x244 - 0xF8];
} Menu;

typedef struct {
    Menu menu;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    u8 x264;
    u8 pad265[0x268 - 0x265];
    s32 x268;
    u8 pad26C[0x274 - 0x26C];
    u8 x274;
    u8 pad275[0x380 - 0x275];
    s32 x380;
    s32 x384;
    s32 x388;
    s32 x38C;
    u8 x390;
} Obj;

typedef struct {
    u8 pad0[0x3C];
    u8 *x3C;
} Glob;

extern u8 D_00171DF5[];
extern u8 D_00220A20;
extern u8 D_00220A21;
extern char D_00220E40[];
extern char D_00220E48[];
extern Glob *mp_session;

extern void func_L00_0071BE28(Menu *, s32, u32);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern void func_L00_0071B3C8(Menu *);
extern s32 mp_screen_set_selection(Menu *, s32, s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void *func_L00_0070A0C8(VObj *);
extern void *func_L00_0070A138(VObj *);

/* Sets up the member screen: fills the filter list, sizes the title, names the four tabs and picks the first selection. */
void func_L00_00720F08(Obj *p) {
    Menu *menu = &p->menu;
    s32 i;

    func_L00_0071BE28(menu, 0x2D, 0xFFFFFFFF);
    menu->xC0->x58->xE8(menu->xC0, mp_session->x3C + 4);
    {
        const char *labels[2] = {D_00220E40, text_get(0x1A5A)};
        char buf[80];

        menu->xBC->x58->x80(menu->xBC, 2, labels);
        menu->xBC->x58->x20(menu->xBC, 3, 0);
        menu->xBC->x58->xA0(menu->xBC, 1);
        menu->xBC->x58->x54(menu->xBC, 0);
        menu->xD8->x58->x20(menu->xD8, 4, 0);
        menu->xDC->x58->x20(menu->xDC, 4, 0);
        menu->xE0->x58->x20(menu->xE0, 4, 0);
        if (D_00171DF5[0] == 5) {
            f32 s = 0.8f;

            menu->xF4->x58->x48(menu->xF4, s, s);
        }

        for (i = 0; i < 4; i++) {
            menu->xC8[i]->x58->x20(menu->xC8[i], 2, 0);
            menu->xC8[i]->x58->x54(menu->xC8[i], 0);
        }

        libc_sprintf(buf, D_00220E48, text_get(0x1334), text_get(0x1335));
        menu->xC8[1]->x58->x28(menu->xC8[1], buf);
        libc_sprintf(buf, D_00220E48, text_get(0x1336), text_get(0x1337));
        menu->xC8[2]->x58->x28(menu->xC8[2], buf);
    }
    func_L00_0071BEB8(menu, 4, 1, 0x28, 0x2A);
    func_L00_0071BEB8(menu, 5, 2, 3, 0xFFFFFFFF);
    func_L00_0071B3C8(menu);
    mp_screen_set_selection(menu, 0xA, 0);
    {
        u8 one = 1;

        p->x268 = 0;
        p->x260 = 0;
        p->x384 = 0;
        p->x388 = -1;
        p->x38C = -1;
        p->x380 = 0xA;
        p->x274 = one;
        p->x264 = one;
        D_00220A20 = 1;
        D_00220A21 = 1;
    }
    func_L00_0070A138(menu->xB4);
    func_L00_0070A0C8(menu->xB0);
    p->x390 = 0;
}
