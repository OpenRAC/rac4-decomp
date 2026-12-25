#include "common.h"
#include "pal/global_002234A4.h"
#include "pal/multiplayer_menu_items.h"
#include "names/pal/core.h"

typedef struct {
    PalMenuItemMethods base;
    u8 pad24[4];
    void (*label)(PalMenuItem *, const char *);
    u8 pad2C[0x1C];
    void (*scale)(PalMenuItem *, f32, f32);
    u8 pad4C[8];
    void (*select)(PalMenuItem *, s32);
    u8 pad58[0x28];
    s32 (*setItems)(PalMenuItem *, s32, const char **);
    u8 pad84[0x1C];
    void (*enable)(PalMenuItem *, s32);
    u8 padA4[0x44];
    void (*text)(PalMenuItem *, const char *);
} Methods;

typedef struct {
    PalMultiplayerMenu menu;
    u8 pad244[0x1C];
    s32 f260;
    u8 f264;
    u8 pad265[3];
    s32 f268;
    u8 pad26C[8];
    u8 f274;
    u8 pad275[0x10B];
    s32 selected, f384, f388, f38C;
    u8 f390;
} Screen;

typedef struct {
    u8 pad00[0xBD];
    u8 xBD;
} State;

extern State D_00171DB8;
extern u8 D_00220AD0, D_00220AD1;
extern char D_00220F08[], D_00220F10[];
extern s32 libc_sprintf(char *, const char *, ...);
typedef struct {
    u8 pad00[0x3C];
    char *profile;
} Session;
extern void func_L00_0071FC90(s32, s32, u32);
extern void func_L00_0071FFC0(s32, f32, f32);
extern const char *func_0045E850(s32);
extern void *func_L00_0070DEB0(void *);
extern void *func_L00_0070DF20(void *);

static inline void scale(PalMenuItem *item, f32 factor)
{
    ((Methods *)item->f58)->scale(item, factor, factor);
}

/* Configure the member screen, its filter labels and initial selection. */
void func_L00_00724EC8(Screen *p)
{
    PalMultiplayerMenu *menu = &p->menu;
    s32 i;
    func_L00_0071FC90((s32)menu, 0x2D, 0xFFFFFFFF);
    if (D_00171DB8.xBD == 4) {
        func_L00_0071FFC0(menu->f240 | 0x2F, -0.01f, 0.0f);
    }
    ((Methods *)menu->fB0[4]->f58)->text(menu->fB0[4], ((Session *)D_002234A4)->profile + 4);
    {
        const char *labels[2] = {D_00220F08, func_0045E850(0x1A5A)};
        char buf[80];
        ((Methods *)menu->fB0[3]->f58)->setItems(menu->fB0[3], 2, labels);
        menu->fB0[3]->f58->f20(menu->fB0[3], 3, 0);
        ((Methods *)menu->fB0[3]->f58)->enable(menu->fB0[3], 1);
        ((Methods *)menu->fB0[3]->f58)->select(menu->fB0[3], 0);
        menu->fB0[10]->f58->f20(menu->fB0[10], 4, 0);
        menu->fB0[11]->f58->f20(menu->fB0[11], 4, 0);
        menu->fB0[12]->f58->f20(menu->fB0[12], 4, 0);
        if (D_00171DB8.xBD == 5) scale(menu->fB0[17], 0.8f);
        else if (D_00171DB8.xBD == 3) scale(menu->fB0[17], 0.9f);
        for (i = 0; i < 4; i++) {
            menu->fB0[6+i]->f58->f20(menu->fB0[6+i], 2, 0);
            ((Methods *)menu->fB0[6+i]->f58)->select(menu->fB0[6+i], 0);
        }
        libc_sprintf(buf, D_00220F10, func_0045E850(0x1334), func_0045E850(0x1335));
        ((Methods *)menu->fB0[7]->f58)->label(menu->fB0[7], buf);
        libc_sprintf(buf, D_00220F10, func_0045E850(0x1336), func_0045E850(0x1337));
        ((Methods *)menu->fB0[8]->f58)->label(menu->fB0[8], buf);
    }
    func_L00_0071FD20(menu, 4, 1, 0x28, 0x2A);
    func_L00_0071FD20(menu, 5, 2, 3, 0xFFFFFFFF);
    func_L00_0071F230(menu);
    func_L00_0071F750(menu, 10, 0);
    {
        u8 one = 1;
        p->f268 = 0;
        p->f260 = 0;
        p->f384 = 0;
        p->f388 = -1;
        p->f38C = -1;
        p->selected = 10;
        p->f274 = one;
        p->f264 = one;
        D_00220AD0 = 1;
        D_00220AD1 = 1;
    }
    func_L00_0070DF20(menu->fB0[1]);
    func_L00_0070DEB0(menu->fB0[0]);
    p->f390 = 0;
}
