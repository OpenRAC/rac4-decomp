#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct Pair {
    s32 a;
    s32 b;
} Pair;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    s32 (*x20)(VObj *, s32, s32);
    u8 pad24[0x54 - 0x24];
    void (*x54)(VObj *, s32);
    u8 pad58[0x80 - 0x58];
    s32 (*x80)(VObj *, s32, Pair *);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(VObj *, s32);
    u8 padA4[0xD4 - 0xA4];
    void (*xD4)(VObj *, s32);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xB0 - 0xA4];
    VObj *xB0;
    VObj *xB4;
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
    u8 padF4[0x240 - 0xF4];
    s32 x240;
    u8 pad244[0x26C - 0x244];
    s32 x26C;
    s32 x270;
    u8 pad274[0x6E0 - 0x274];
    s32 x6E0;
    u8 pad6E4[0x2AE8 - 0x6E4];
    u8 x2AE8;
} Obj;

typedef struct Cfg {
    u8 pad0[0x34];
    s32 x34;
    u8 pad38[0x167E - 0x38];
    u8 x167E;
} Cfg;

typedef struct {
    u8 pad0[0x60];
    s32 x60;
} Glob;

extern Cfg online_session_state;
extern Glob *mp_menu_manager;
extern u8 D_00220A21;
extern u8 D_00220A20;

extern void func_L00_0071BE28(Obj *, s32, u32);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern void func_L00_0071B3C8(Obj *);
extern s32 text_get(s32);
extern void func_L00_0070A0C8(VObj *);
extern void func_L00_0070A138(VObj *);

/* Opens a menu screen: sets the title and three footer prompts, puts its rows in their starting
   state and fills a two-choice item. */
void func_L00_0074ACE8(Obj *menu) {
    Pair choices;
    Pair choices_init;

    func_L00_0071BE28(menu, 0x27, 0xFFFFFFFF);
    menu->xB8->x58->x20(menu->xB8, 4, 0);
    menu->xBC->x58->x20(menu->xBC, 4, 0);
    menu->xC0->x58->x20(menu->xC0, 4, 0);
    menu->xC4->x58->x20(menu->xC4, 4, 0);
    menu->xC8->x58->x20(menu->xC8, 4, 0);
    menu->xCC->x58->x20(menu->xCC, 4, 0);
    if (online_session_state.x167E) {
        menu->xD0->x58->x20(menu->xD0, 4, 0);
    } else {
        menu->xD0->x58->x20(menu->xD0, 1, 0);
    }
    gui_element_set_visible(menu->x240 | 0x37, 0);
    gui_element_set_visible(menu->x240 | 7, 0);
    gui_element_set_visible(menu->x240 | 8, 0);
    gui_element_set_visible(menu->x240 | 6, 0);
    menu->xDC->x58->x20(menu->xDC, 2, 0);
    choices_init.a = text_get(0x342D);
    choices_init.b = text_get(0x342E);
    choices = choices_init;
    menu->xE0->x58->x80(menu->xE0, 2, &choices);
    menu->xE0->x58->x20(menu->xE0, 3, 0);
    menu->xE0->x58->xA0(menu->xE0, 1);
    menu->xE0->x58->x54(menu->xE0, 0);
    menu->xE4->x58->x20(menu->xE4, 2, 0);
    menu->xE8->x58->x20(menu->xE8, 2, 0);
    menu->xEC->x58->x20(menu->xEC, 2, 0);
    menu->xF0->x58->x20(menu->xF0, 2, 0);
    menu->xD8->x58->x20(menu->xD8, 2, 0);
    menu->xD8->x58->x54(menu->xD8, 0);
    menu->xD4->x58->xD4(menu->xD4, mp_menu_manager->x60);
    func_L00_0071BEB8(menu, 0x41, 1, 0x23, 0x24);
    func_L00_0071BEB8(menu, 0x37, 2, 0x15, 0xFFFFFFFF);
    func_L00_0071BEB8(menu, 0x42, 3, 0x10, 0xFFFFFFFF);
    func_L00_0071B3C8(menu);
    menu->x26C = 0;
    menu->x270 = 2;
    menu->x2AE8 = online_session_state.x34 > 0;
    menu->xB4->x58->x20(menu->xB4, 1, 0);
    menu->xB0->x58->x20(menu->xB0, 1, 0);
    D_00220A20 = 1;
    D_00220A21 = 1;
    func_L00_0070A0C8(menu->xB0);
    func_L00_0070A138(menu->xB4);
    menu->x6E0 = -1;
    menu->xA0 = 0x1F;
}
