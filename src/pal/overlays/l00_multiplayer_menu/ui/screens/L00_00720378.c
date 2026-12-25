#include "common.h"
#include "names/pal/core.h"

typedef struct MenuWidget MenuWidget;

typedef struct {
    u8 pad00[0x20];
    void (*f20)(MenuWidget *, s32, s32);
    u8 pad24[0xE8 - 0x24];
    void (*fE8)(MenuWidget *, const char *);
} MenuWidgetMethods;

struct MenuWidget {
    u8 pad00[0x58];
    MenuWidgetMethods *f58;
};

typedef struct {
    u8 pad00[0xB0];
    MenuWidget *fB0;
    MenuWidget *fB4;
    MenuWidget *fB8;
    MenuWidget *fBC;
    MenuWidget *fC0;
    MenuWidget *fC4;
    u8 padC8[0x240 - 0xC8];
    s32 f240;
    u8 pad244[0x264 - 0x244];
    s32 f264;
    u8 f268;
    u8 pad269[3];
    s32 f26C;
    s32 f270;
} MenuPage;

extern void func_L00_0071BAF8(u8 *arg0);
extern void func_L00_0071BB90();
extern s32 func_L00_0069F6B8(s32 handle, f32 a, f32 b);
extern void func_L00_0071F230(MenuPage *menu);
extern const char *func_0045E850(s32 id);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);

/* Resets the page, then sets the texts of its four widgets from the page's counts and flags. */
void func_L00_00720378(MenuPage *menu) {
    s8 buf[0x40];

    func_L00_0071BAF8((u8 *)menu);
    func_L00_0071BB90(menu, 0x1A, 0xFFFFFFFF);
    func_L00_0069F6B8(menu->f240, 0.0f, 0.0f);
    func_L00_0071F230(menu);
    menu->fC0->f58->f20(menu->fC0, 1, 0);
    menu->fC4->f58->f20(menu->fC4, 1, 0);
    if (menu->f264 == 0) {
        menu->fB0->f58->fE8(menu->fB0, func_0045E850(0x1672));
    } else {
        libc_sprintf(buf, (s8 *)func_0045E850(0x1671), menu->f264);
        menu->fB0->f58->fE8(menu->fB0, (const char *)buf);
    }
    if (menu->f26C == 0) {
        menu->fB4->f58->fE8(menu->fB4, func_0045E850(0x168C));
    } else {
        libc_sprintf(buf, (s8 *)func_0045E850(0x168D), menu->f26C);
        menu->fB4->f58->fE8(menu->fB4, (const char *)buf);
    }
    if (menu->f268 != 0) {
        menu->fB8->f58->fE8(menu->fB8, func_0045E850(0x1673));
    } else {
        menu->fB8->f58->fE8(menu->fB8, func_0045E850(0x1674));
    }
    if (menu->f270 != 0) {
        menu->fBC->f58->fE8(menu->fBC, func_0045E850(0x192E));
    } else {
        menu->fBC->f58->fE8(menu->fBC, func_0045E850(0x192D));
    }
}
