#include "common.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C;
} Rec2;
typedef struct {
    u8 a[0x40];
    u8 b[0x40];
    u8 c[0x40];
    u8 d[0x40];
    s32 h;
} Slot;
typedef struct {
    u8 b[8];
} Desc;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
} Menu;

extern u32 func_0049A9D8(void *descriptor, s32 sectorBase);
extern void func_0049CF38(s32 kind, s32 index);
extern void func_0049CF80(s32 a, s32 b);
extern void func_0049D060(s32 arg0, s32 arg1, s32 arg2);
extern void func_0049D138(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void func_0049DEA8(s32 param_a, s32 param_b, s32 source);
extern void func_0049DFB8(s32 player, s32 count);
extern s32 func_004A2798(s32 *arg0, s32 arg1);
extern void func_004CB720(void);
extern void func_004CBD68(s32 index);
extern s32 func_004CBDD0(s32 arg0);
extern s32 func_004CBE30(s32 arg0);
extern void func_004CC2E0(void);
extern void func_004D3108(void);
extern s32 func_00506000(u32 id, s32 enabled);
extern s32 func_005062D0(s32 handle, u32 value);
extern s32 func_00506590(u32 id, s32 amount);
extern s32 func_005071B8(u32 id, u32 value);

extern s32 memcard_state[][8];
extern Rec2 D_003D2688[];
extern Desc D_001CDB98[];
extern Desc D_001CDFD0[];
extern s32 save_select_gui;
extern Slot save_slot_widgets[];
extern Menu save_dialog;

s32 save_menu_mode = -1;

/* Fills the four save-slot rows of the menu and selects the first used one. A used slot shows one of twenty pictures, by a
 * number of its save; an unused one shows one of the last four. */
void func_004CA5E0(void) {
    s32 i;

    func_004CC2E0();
    save_dialog.f4 = -1;
    if (!save_menu_mode)
        save_dialog.f0 = 0x14;
    else
        save_dialog.f0 = 4;
    for (i = 0; i < 4; i++) {
        if (func_004CBE30(i) && save_dialog.f4 == -1)
            save_dialog.f4 = i;
        func_005062D0(func_004A2798(&save_select_gui, D_003D2688[i].f0), (u32)save_slot_widgets[i].a);
        func_005062D0(func_004A2798(&save_select_gui, D_003D2688[i].f4), (u32)save_slot_widgets[i].b);
        func_005062D0(func_004A2798(&save_select_gui, D_003D2688[i].f8), (u32)save_slot_widgets[i].c);
        func_005062D0(func_004A2798(&save_select_gui, D_003D2688[i].fC), (u32)save_slot_widgets[i].d);
        func_00506000(func_004A2798(&save_select_gui, D_003D2688[i].f0), 0);
        func_00506000(func_004A2798(&save_select_gui, D_003D2688[i].f4), 0);
        func_00506000(func_004A2798(&save_select_gui, D_003D2688[i].f8), 0);
        func_00506000(func_004A2798(&save_select_gui, D_003D2688[i].fC), 0);
        func_00506000(func_004A2798(&save_select_gui, D_003D2688[i].f1C), 0);
        func_00506000(func_004A2798(&save_select_gui, D_003D2688[i].f18), 0);
        save_slot_widgets[i].h = func_0049A9D8(func_004CBDD0(i) ? &D_001CDFD0[memcard_state[i][13] % 20] : &D_001CDFD0[16 + i], -1);
        func_00506590(func_004A2798(&save_select_gui, D_003D2688[i].f10), 1);
        func_005071B8(func_004A2798(&save_select_gui, D_003D2688[i].f10), save_slot_widgets[i].h);
    }
    func_0049DEA8(0, 0, func_004A2798(&save_select_gui, 0xC));
    func_0049DFB8(0, 1);
    {
        s32 group = save_select_gui;
        func_0049D138(0, 0, group, func_004A2798(&save_select_gui, 0xC), 0);
    }
    if (save_dialog.f4 == -1) {
        func_0049CF80(0, 0);
    } else {
        func_0049D060(0, 0, 1);
        func_0049CF38(0, 0);
    }
    func_004CBD68(save_dialog.f4);
    save_dialog.f10 = func_0049A9D8(D_001CDB98, -1);
    func_00506590(func_004A2798(&save_select_gui, 7), 1);
    func_005071B8(func_004A2798(&save_select_gui, 7), save_dialog.f10);
    save_dialog.f14 = func_0049A9D8(D_001CDB98 - 12, -1);
    func_00506590(func_004A2798(&save_select_gui, 1), 1);
    func_005071B8(func_004A2798(&save_select_gui, 1), save_dialog.f14);
    func_004D3108();
    func_004CB720();
}
