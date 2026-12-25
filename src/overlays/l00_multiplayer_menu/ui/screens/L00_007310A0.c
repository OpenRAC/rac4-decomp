#include "common.h"
#include "names/level_00.h"

typedef struct Obj Obj;
typedef struct { s32 f0, f4, f8, fC, f10; s32 (*f14)(Obj *, s32); } VT;
struct Obj { s32 f0, f4; VT *vt; };
typedef struct { s32 f0, f4, f8, fC, f10, index; } Node;
typedef struct { s32 f0; Node *node; } Manager;

typedef struct Widget Widget;
typedef struct { u8 pad0[0x20]; void (*f20)(Widget *, s32, s32); } WidgetVT;
struct Widget { u8 pad0[0x58]; WidgetVT *f58; };

typedef struct {
    u8 pad0[0xB0];
    Widget *fB0;
    Widget *fB4;
    Widget *fB8;
    Widget *fBC;
    Widget *fC0;
    Widget *fC4;
    Widget *fC8;
    u8 padCC[0x240 - 0xCC];
    s32 gui_id_base;
} Menu;

typedef struct {
    u8 pad0[0xB444];
    s32 xB444;
    u8 pad1[0xB8B8 - 0xB448];
    s32 xB8B8;
    s32 xB8BC;
} Table;

extern s32 D_00220474;
extern Manager gui_manager_level[];
extern s32 D_00223290;
extern s32 D_00223294;
extern s32 D_002233C8;
extern s32 D_002233CC;
extern Table D_1C2040;
extern u8 D_1F0C890[];

extern int func_00126A30();
extern s32 func_00126A90(void);
extern void func_001634A8(s32 repeat);
extern u32 func_00163808(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern s32 func_005662C0(s32);
extern s32 func_0062A4C8(s32);
extern s32 func_0069D5D8(s32 handle, u32 resource);
extern void func_L00_005FF190(void);
extern void func_L00_005FFA48(void);
extern void func_L00_0062A810(s32, s32, s32);
extern Obj *func_L00_00698288(int a0, int a1);
extern Manager *func_L00_00698D80();
extern s32 func_L00_0069D028(s32, s32);
extern void func_L00_006A62B0(Obj *, s32);
extern void func_L00_0071B3C8(Menu *menu);
extern void func_L00_0071BE28(Menu *, s32, u32);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);

// Sets up the menu's entries: loads the selected bundle and shows or hides the widgets.
void func_L00_007310A0(Menu *menu) {
    s32 heap;
    Manager *m;
    Node *n;
    s32 page;
    Obj *o;
    Obj *p;

    func_L00_0071BE28(menu, 0x11, 0xFFFFFFFF);
    func_L00_0071B3C8(menu);
    func_L00_005FFA48();
    func_L00_005FF190();
    heap = func_00126A90();
    D_002233C8 = 0;
    D_002233CC = func_00126A30(heap, 0x60);
    func_005662C0(heap);
    D_00223290 = (s32)D_1F0C890 & ~0x3F;
    D_00223294 = D_00223290 + 0x4000;
    if (gui_manager_level[0].node) {
        m = gui_manager_level;
    } else {
        m = func_L00_00698D80();
    }
    n = m->node;
    page = n ? *(s32 *)((u32)n + ((u32)n->index << 2)) : 0;
    o = func_L00_00698288(page, menu->gui_id_base | 0xC);
    if (o && o->vt->f14(o, D_00220474)) {
        p = o;
    } else {
        p = 0;
    }
    if (D_1C2040.xB8BC) {
        func_001634A8(1);
        func_00163808(0, D_00223290, D_1C2040.xB8B8 + D_1C2040.xB444, D_1C2040.xB8BC, 0, 0, 0);
        func_L00_0062A810(func_0062A4C8(1), D_00223290, D_00223294);
    } else {
        func_L00_0062A810(func_0062A4C8(1), 0, 0);
    }
    func_L00_006A62B0(p, func_0062A4C8(1));
    menu->fB0->f58->f20(menu->fB0, 1, 0);
    menu->fB4->f58->f20(menu->fB4, 1, 0);
    menu->fB8->f58->f20(menu->fB8, 1, 0);
    menu->fBC->f58->f20(menu->fBC, 2, 0);
    menu->fC0->f58->f20(menu->fC0, 2, 0);
    menu->fC4->f58->f20(menu->fC4, 1, 0);
    menu->fC8->f58->f20(menu->fC8, 2, 0);
    func_L00_0069D028(menu->gui_id_base | 0xB, 0);
    func_L00_0069D028(menu->gui_id_base | 7, 0);
    func_L00_0069D028(menu->gui_id_base | 8, 0);
    func_L00_0069D028(menu->gui_id_base | 6, 0);
    func_L00_0069D028(menu->gui_id_base | 3, 0);
    func_L00_0069D028(menu->gui_id_base | 2, 0);
    func_L00_0069D028(menu->gui_id_base | 5, 0);
    func_L00_0069D028(menu->gui_id_base | 4, 0);
    func_0069D5D8(menu->gui_id_base | 0xC, 1);
    func_L00_0071BEB8(menu, 0x20, 2, 0xF, 0x10);
}
