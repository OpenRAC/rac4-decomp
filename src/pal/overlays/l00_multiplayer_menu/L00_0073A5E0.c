#include "common.h"

extern void func_L00_0070CD80(s32 arg0, s32 arg1);
extern s32 func_L00_0070CC40(void *, s32, s32, s32);
extern s16 func_L00_00764420(int arg0);

typedef struct Widget Widget;
typedef struct {
    u8 pad0[0xA8];
    s32 (*selection)(Widget *);
    u8 padAC[0x2C];
    s32 (*value)(Widget *);
} WidgetMethods;

struct Widget {
    u8 pad0[0x58];
    WidgetMethods *methods;
};

typedef struct {
    u8 pad0[0xC0];
    Widget *xC0, *xC4, *xC8, *xCC, *xD0;
    u8 padD4[0x260 - 0xD4];
    u8 settings[1];
} Menu;

void func_L00_0073A5E0(Menu *menu)
{
    u8 *p;
    s32 v;

    if (menu->xC0->methods->selection(menu->xC0) == 0) {
        func_L00_0070CD80((s32)menu->settings, 5);
    } else if (menu->xC0->methods->selection(menu->xC0) == 1) {
        func_L00_0070CC40(menu->settings, 5, 2, 0);
    } else if (menu->xC0->methods->selection(menu->xC0) == 2) {
        func_L00_0070CC40(menu->settings, 5, 2, 3);
    } else if (menu->xC0->methods->selection(menu->xC0) == 3) {
        func_L00_0070CC40(menu->settings, 5, 2, 4);
    } else if (menu->xC0->methods->selection(menu->xC0) == 4) {
        func_L00_0070CC40(menu->settings, 5, 2, 1);
    } else if (menu->xC0->methods->selection(menu->xC0) == 5) {
        func_L00_0070CC40(menu->settings, 5, 2, 2);
    }
    p = menu->settings;

    v = menu->xC4->methods->selection(menu->xC4);
    if (v == 0) {
        func_L00_0070CD80((s32)p, 3);
    } else {
        func_L00_0070CC40(p, 3, 2, func_L00_00764420(v - 1));
    }

    if (menu->xC8->methods->selection(menu->xC8) == 0) {
        func_L00_0070CD80((s32)p, 0x2A);
    } else if (menu->xC8->methods->selection(menu->xC8) == 1) {
        func_L00_0070CC40(p, 0x2A, 2, 0);
    } else if (menu->xC8->methods->selection(menu->xC8) == 2) {
        func_L00_0070CC40(p, 0x2A, 2, 1);
    }

    v = menu->xCC->methods->value(menu->xCC);
    if (v == 0) {
        func_L00_0070CD80((s32)p, 4);
    } else {
        func_L00_0070CC40(p, 4, 1, v);
    }
    func_L00_0070CC40(p, 0x3A, 2, 0);
    func_L00_0070CC40(p, 0x44, 2, menu->xD0->methods->selection(menu->xD0));
    func_L00_0070CC40(p, 0, 4, 0);
}
