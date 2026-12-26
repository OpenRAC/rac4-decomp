#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Obj Obj;
typedef struct { s32 f0, f4, f8, fC, f10; s32 (*f14)(Obj *, s32); } VT;
struct Obj { s32 f0, f4; VT *vt; };
typedef struct { s32 f0, f4, f8, fC, f10, index; } Node;
typedef struct { s32 f0; Node *node; } Manager;

typedef struct Widget Widget;
typedef struct { u8 pad0[0x20]; void (*set_state)(Widget *, s32, s32); } WidgetMethods;
struct Widget { u8 pad0[0x58]; WidgetMethods *vtable; };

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
} SignOnScreen;

typedef struct {
    u8 pad0[0xB444];
    s32 xB444;
    u8 pad1[0xB8B8 - 0xB448];
    s32 xB8B8;
    s32 xB8BC;
} DiscFileTable;

extern s32 D_00220474;
extern Manager gui_manager_level[];
extern s32 mp_signon_load_buffer;
extern s32 D_00223294;
extern s32 dnas_signon_state;
extern s32 dnas_saved_thread_priority;
extern DiscFileTable disc_file_table_short;
extern u8 mp_signon_load_area[];

extern int change_thread_priority();
extern s32 get_thread_id(void);
extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern s32 func_005662C0(s32);
extern s32 func_0062A4C8(s32);
extern s32 func_0069D5D8(s32 handle, u32 resource);
extern void func_L00_005FF190(void);
extern void disc_read_cancel_if_busy(void);
extern void func_L00_0062A810(s32, s32, s32);
extern Obj *func_L00_00698288(int a0, int a1);
extern Manager *func_L00_00698D80();
extern s32 func_L00_0069D028(s32, s32);
extern void func_L00_006A62B0(Obj *, s32);
extern void mp_screen_start_widgets(SignOnScreen *menu);
extern void mp_screen_setup_frame(SignOnScreen *, s32, u32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);

// Sets up the menu's entries: loads the selected bundle and shows or hides the widgets.
void mp_signon_screen_enter(SignOnScreen *menu) {
    s32 heap;
    Manager *m;
    Node *n;
    s32 page;
    Obj *o;
    Obj *p;

    mp_screen_setup_frame(menu, 0x11, 0xFFFFFFFF);
    mp_screen_start_widgets(menu);
    disc_read_cancel_if_busy();
    func_L00_005FF190();
    heap = get_thread_id();
    dnas_signon_state = 0;
    dnas_saved_thread_priority = change_thread_priority(heap, 0x60);
    func_005662C0(heap);
    mp_signon_load_buffer = (s32)mp_signon_load_area & ~0x3F;
    D_00223294 = mp_signon_load_buffer + 0x4000;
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
    if (disc_file_table_short.xB8BC) {
        disc_read_wait(1);
        disc_read_blocking(0, mp_signon_load_buffer, disc_file_table_short.xB8B8 + disc_file_table_short.xB444, disc_file_table_short.xB8BC, 0, 0, 0);
        func_L00_0062A810(func_0062A4C8(1), mp_signon_load_buffer, D_00223294);
    } else {
        func_L00_0062A810(func_0062A4C8(1), 0, 0);
    }
    func_L00_006A62B0(p, func_0062A4C8(1));
    menu->fB0->vtable->set_state(menu->fB0, 1, 0);
    menu->fB4->vtable->set_state(menu->fB4, 1, 0);
    menu->fB8->vtable->set_state(menu->fB8, 1, 0);
    menu->fBC->vtable->set_state(menu->fBC, 2, 0);
    menu->fC0->vtable->set_state(menu->fC0, 2, 0);
    menu->fC4->vtable->set_state(menu->fC4, 1, 0);
    menu->fC8->vtable->set_state(menu->fC8, 2, 0);
    func_L00_0069D028(menu->gui_id_base | 0xB, 0);
    func_L00_0069D028(menu->gui_id_base | 7, 0);
    func_L00_0069D028(menu->gui_id_base | 8, 0);
    func_L00_0069D028(menu->gui_id_base | 6, 0);
    func_L00_0069D028(menu->gui_id_base | 3, 0);
    func_L00_0069D028(menu->gui_id_base | 2, 0);
    func_L00_0069D028(menu->gui_id_base | 5, 0);
    func_L00_0069D028(menu->gui_id_base | 4, 0);
    func_0069D5D8(menu->gui_id_base | 0xC, 1);
    mp_screen_set_image(menu, 0x20, 2, 0xF, 0x10);
}
