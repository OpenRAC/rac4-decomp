/* cflags: -fno-cse-follow-jumps */
#include "common.h"
#include "names/pal/level_00.h"

typedef struct VTable {
    u8 _p0[0x20];
    void (*show)(void *, s32, s32);
    u8 _p24[0x44 - 0x24];
    s32 (*get)(void *);
} VTable;

typedef struct Item {
    u8 _p0[0x4C];
    s32 x4C;
    u8 _p50[0x58 - 0x50];
    VTable *vt;
} Item;

typedef struct Self {
    u8 _p0[0xB0];
    Item *items[0x10];
    Item *xF0;
    u8 _pF4[4];
    Item *xF8;
    u8 _pFC[0x230 - 0xFC];
    s32 focused_item;
    u8 _p234[0xCBC - 0x234];
    s32 entry_count;
    s32 page_offset;
    s32 refresh_frames;
    u8 _pCC8[0x112C - 0xCC8];
    u8 x112C;
} Self;

typedef struct Ctx {
    u8 _p0[0x94];
    s32 x94;
    u8 _p98[0x118 - 0x98];
    s32 next_screen;
} Ctx;

typedef struct Session {
    u8 _p0[0x44];
    void *x44;
} Session;

extern Ctx *mp_menu_manager;
extern Session *D_002234A4;
extern u8 D_00221080[];

extern void func_L00_007697C0(s32 id);
extern s32 func_0045E850(s32);
extern s32 func_L00_0071D890(Ctx *a0, s32 a1, void *a2, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);
extern s32 func_L00_0071F3B8(Self *, s32);
extern void func_L00_0071F8B0(Self *, u32);
extern void func_L00_00734AD0(Self *);
extern void func_L00_007350D8(Self *);
extern void func_L00_00735198(Self *);
extern void func_L00_007334E0(s32);
extern void func_L00_00775BF8(void *);
extern s32 func_L00_00734A88(Self *, s32);

/* Input of the lobby list screen. Keeps the 16 rows current, pages with inputs 14 and 15,
   refreshes on request (at most once every 150 frames), opens the create game screen, joins the
   chosen row, and on back asks for confirmation before signing out. */
s32 func_L00_00734790(Self *menu, s32 input) {
    Ctx *menu_state = mp_menu_manager;
    s32 v;
    void *session_list;
    Item *it;
    Ctx *c;
    Ctx *c2;
    s32 page_offset;
    s32 page_step;

    menu->xF0->vt->show(menu->xF0, 4, 0);
    v = menu->refresh_frames + 1;
    menu->refresh_frames = v;
    if (v > 0x96) {
        menu->xF8->vt->show(menu->xF8, 4, 0);
    } else {
        if (menu->focused_item == 0x12) {
            menu->focused_item = 0x10;
        }
        menu->xF8->vt->show(menu->xF8, 3, 0);
    }
    v = menu->focused_item;
    if (v != -1) {
        it = menu->items[v];
        func_L00_0071F8B0(menu, it->vt->get(it));
    } else {
        func_L00_0071F8B0(menu, 0xFFFFFFFF);
    }
    if (menu->refresh_frames == 0x19) {
        func_L00_00734AD0(menu);
    }
    if (func_L00_0071F3B8(menu, input) != 0) {
        return 1;
    }
    if (input == 5) {
        func_L00_007697C0(5);
        c = mp_menu_manager;
        if (func_L00_0071D890(c, func_0045E850(0xF64), (void *)func_0045E850(0x1031), 3, 0.6f, 0, 0, 0) != 1) {
            return 1;
        }
        func_L00_007350D8(menu);
        func_L00_00735198(menu);
    }
    if (input == 7) {
        v = menu->focused_item;
        if (v == 0x10) {
            func_L00_007334E0(menu_state->x94);
            mp_menu_manager->next_screen = 0xC;
        } else if (v == 0x12) {
            session_list = D_002234A4;
            if (session_list != NULL) {
                session_list = ((Session *)session_list)->x44;
            } else {
                session_list = NULL;
            }
            if (session_list == NULL) {
                return 0;
            }
            func_L00_00775BF8(session_list);
            menu->refresh_frames = 0;
        } else if ((u32)v < 0x10) {
            if (func_L00_00734A88(menu, menu->items[v]->x4C) != 0) {
                mp_menu_manager->next_screen = 0x21;
                menu->x112C = 1;
            } else {
                c2 = mp_menu_manager;
                func_L00_0071D890(c2, func_0045E850(0x1FCF), D_00221080, 4, 0.6f, 0, 0, 0);
            }
            return 1;
        }
    } else if ((u32)(input - 14) < 2) {
        if (menu->entry_count <= 0x10) {
            return 0;
        }
        page_step = 0x10;
        if (input == 14) {
            page_step = -0x10;
        }
        page_offset = menu->page_offset + page_step;
        if (page_offset >= 0 && page_offset < menu->entry_count) {
            menu->page_offset = page_offset;
        }
        func_L00_00734AD0(menu);
    }
    return 0;
}
