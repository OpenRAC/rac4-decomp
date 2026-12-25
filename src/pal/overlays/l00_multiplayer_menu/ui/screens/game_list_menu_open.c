/* cflags: -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "common.h"
#include "names/pal/levels.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x7C - 0x4C];
    void (*x7C)(VObj *);
    s32 (*x80)(VObj *, s32, s32 *);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(VObj *, s32);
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
    VObj *xF4;
    VObj *xF8;
    VObj *xFC;
    VObj *x100;
    VObj *x104;
    VObj *x108;
    u8 pad10C[0x240 - 0x10C];
    s32 gui_id_base;
    u8 pad244[0x260 - 0x244];
    u8 x260[0x6C4 - 0x260];
    u8 filters_ready;
    u8 x6C5;
    u8 refresh;
    u8 pad6C7[0x6D0 - 0x6C7];
    s32 results[5][0xBE];
    u8 x15A8[0xBE];
} Obj;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

typedef struct {
    u8 pad0[0x14];
    u8 x14;
} Sub;

typedef struct {
    u8 pad0[0x44];
    Sub *x44;
} Glob;

extern State D_00171DB8;
extern u8 D_00220AD0;
extern u8 D_00220AD1;
extern Glob *D_002234A4;

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071FD20(void *, s32, s32, s32, u32);
extern void func_L00_0071F230(Obj *);
extern void func_L00_0071F750(Obj *, s32, s32);
extern s32 func_0045E850(s32);
extern void func_L00_00710A60(void *, s32, s32, s32);
extern void func_L00_00710CD8(void *);
extern void func_L00_0073A410(Obj *);
extern s32 func_00506000(s32, s32);
extern void func_L00_0070DEB0(VObj *);
extern void func_L00_0070DF20(VObj *);

/* Opens the game list screen: sets up the filters the first time, clears the five result columns
   and the flags of its 190 rows, sets the widget states and asks for a fresh list. */
void game_list_menu_open(Obj *menu) {
    s32 empty_label;
    s32 i;
    s32 v;
    s32 t;

    func_L00_0071FC90(menu, 0x37, 0xFFFFFFFF);
    func_L00_0071FD20(menu, 0x21, 1, 0x33, 0x34);
    func_L00_0071FD20(menu, 0x22, 2, 0x23, 0xFFFFFFFF);
    func_L00_0071F230(menu);
    menu->xB4->x58->x20(menu->xB4, 1, 0);
    menu->xB0->x58->x20(menu->xB0, 1, 0);
    menu->xEC->x58->x20(menu->xEC, 1, 0);
    v = D_00171DB8.xBD;
    if (v == 3) {
        f32 s = 0.9f;
        menu->x104->x58->x48(menu->x104, s, s);
        s = 0.8f;
        menu->x108->x58->x48(menu->x108, s, s);
    } else if (t = v - 4, (u8)t < 2) {
        f32 s = 0.8f;
        menu->xF8->x58->x48(menu->xF8, s, s);
        menu->xFC->x58->x48(menu->xFC, s, s);
        menu->x100->x58->x48(menu->x100, s, s);
        menu->x104->x58->x48(menu->x104, s, s);
        menu->x108->x58->x48(menu->x108, s, s);
    }
    if (menu->filters_ready == 0) {
        func_L00_00710A60(menu->x260, 0x3A, 2, 0);
        func_L00_00710A60(menu->x260, 0x44, 2, 0);
        func_L00_00710A60(menu->x260, 0, 4, 0);
        func_L00_0073A410(menu);
        menu->filters_ready = 1;
    }
    func_L00_00710CD8(menu->x260);
    empty_label = func_0045E850(0x1008);
    for (i = 0; i < 0xBE; i++) {
        menu->results[0][i] = -1;
        menu->results[1][i] = -1;
        menu->results[2][i] = -1;
        menu->results[3][i] = -1;
        menu->results[4][i] = -1;
        menu->x15A8[i] = 0;
    }
    menu->xB8->x58->x20(menu->xB8, 2, 0);
    menu->xBC->x58->x20(menu->xBC, 2, 0);
    menu->xC0->x58->x20(menu->xC0, 4, 0);
    menu->xC4->x58->x20(menu->xC4, 4, 0);
    menu->xC8->x58->x20(menu->xC8, 4, 0);
    menu->xCC->x58->x20(menu->xCC, 4, 0);
    menu->xD0->x58->x20(menu->xD0, 4, 0);
    menu->xD4->x58->x20(menu->xD4, 4, 0);
    menu->xD8->x58->xA0(menu->xD8, 1);
    menu->xD8->x58->x80(menu->xD8, 1, &empty_label);
    menu->xD8->x58->x20(menu->xD8, 3, 0);
    menu->xDC->x58->x7C(menu->xDC);
    menu->xDC->x58->x20(menu->xDC, 3, 0);
    menu->xE0->x58->x20(menu->xE0, 2, 0);
    menu->xE4->x58->x20(menu->xE4, 2, 0);
    menu->xE8->x58->x20(menu->xE8, 2, 0);
    menu->xF0->x58->x20(menu->xF0, 3, 0);
    menu->xF4->x58->x20(menu->xF4, 3, 0);
    menu->xF8->x58->x20(menu->xF8, 2, 0);
    menu->xFC->x58->x20(menu->xFC, 2, 0);
    menu->x100->x58->x20(menu->x100, 2, 0);
    menu->x104->x58->x20(menu->x104, 2, 0);
    menu->x108->x58->x20(menu->x108, 2, 0);
    func_00506000(menu->gui_id_base | 0x18, 0);
    func_00506000(menu->gui_id_base | 0x19, 0);
    func_00506000(menu->gui_id_base | 0x17, 0);
    D_002234A4->x44->x14 = 0;
    menu->refresh = 1;
    func_L00_0071F750(menu, 9, 0);
    v = menu->xA0;
    if (v == 0x21) {
        menu->xA0 = 0x1B;
    }
    D_00220AD0 = 1;
    D_00220AD1 = 1;
    func_L00_0070DF20(menu->xB4);
    func_L00_0070DEB0(menu->xB0);
    menu->x6C5 = 0;
}
