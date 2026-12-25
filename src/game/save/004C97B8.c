#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void func_004CB440(void);
extern s32 func_004CAF90(s32);
extern s32 func_004CAF30(s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 func_00506120(s32, s32);
extern s32 func_00499CA0(void *, s32);
extern void func_0049D170(s32, s32, s32);
extern void func_0049D280(s32, s32);
extern void func_0049C400(s32, s32, s32, s32, s32);
extern void func_0049C248(s32, s32);
extern void func_0049C328(s32, s32, s32);
extern void func_0049C200(s32, s32);
extern void func_004CAEC8(s32);
extern void func_004D21F8(void);
extern void func_004CA888(void);

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C;
} Rec;
typedef struct {
    u8 pad[0x34];
    Rec r[4];
} T171948;
typedef struct {
    char s[4][0x40];
    s32 h;
} Slot;
typedef struct { u8 b[8]; } Desc;
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
} State;

extern T171948 memcard_state;
extern Rec D_003D2618[];
extern Desc D_001CDF50[];
extern Desc D_001CDB18[];
extern s32 save_select_gui;
extern Slot save_slot_widgets[];
extern State save_dialog;
s32 save_menu_mode = -1;

/* Builds the four slot panels of the memory card screen: names, hidden widgets, pictures, then the shared title pictures. */
void func_004C97B8(void) {
    s32 i;
    s32 title;
    Desc *desc;

    func_004CB440();
    save_dialog.f4 = -1;
    if (save_menu_mode == 0) {
        save_dialog.f0 = 0x14;
    } else {
        save_dialog.f0 = 4;
    }
    for (i = 0; i < 4; i++) {
        if (func_004CAF90(i) && save_dialog.f4 == -1) {
            save_dialog.f4 = i;
        }
        gui_element_set_text(ui_id_offset(&save_select_gui, D_003D2618[i].f0), save_slot_widgets[i].s[0]);
        gui_element_set_text(ui_id_offset(&save_select_gui, D_003D2618[i].f4), save_slot_widgets[i].s[1]);
        gui_element_set_text(ui_id_offset(&save_select_gui, D_003D2618[i].f8), save_slot_widgets[i].s[2]);
        gui_element_set_text(ui_id_offset(&save_select_gui, D_003D2618[i].fC), save_slot_widgets[i].s[3]);
        gui_element_set_visible(ui_id_offset(&save_select_gui, D_003D2618[i].f0), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, D_003D2618[i].f4), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, D_003D2618[i].f8), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, D_003D2618[i].fC), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, D_003D2618[i].f1C), 0);
        gui_element_set_visible(ui_id_offset(&save_select_gui, D_003D2618[i].f18), 0);
        save_slot_widgets[i].h =
            func_00499CA0(func_004CAF30(i) ? &D_001CDF50[memcard_state.r[i].f0 % 20] : &D_001CDF50[16 + i], -1);
        gui_element_set_image_index(ui_id_offset(&save_select_gui, D_003D2618[i].f10), 1);
        func_00506120(ui_id_offset(&save_select_gui, D_003D2618[i].f10), save_slot_widgets[i].h);
    }
    func_0049D170(0, 0, ui_id_offset(&save_select_gui, 0xC));
    func_0049D280(0, 1);
    title = save_select_gui;
    func_0049C400(0, 0, title, ui_id_offset(&save_select_gui, 0xC), 0);
    if (save_dialog.f4 == -1) {
        func_0049C248(0, 0);
    } else {
        func_0049C328(0, 0, 1);
        func_0049C200(0, 0);
    }
    func_004CAEC8(save_dialog.f4);
    desc = D_001CDB18;
    save_dialog.f10 = func_00499CA0(desc, -1);
    gui_element_set_image_index(ui_id_offset(&save_select_gui, 7), 1);
    func_00506120(ui_id_offset(&save_select_gui, 7), save_dialog.f10);
    save_dialog.f14 = func_00499CA0(desc - 12, -1);
    gui_element_set_image_index(ui_id_offset(&save_select_gui, 1), 1);
    func_00506120(ui_id_offset(&save_select_gui, 1), save_dialog.f14);
    func_004D21F8();
    func_004CA888();
}
