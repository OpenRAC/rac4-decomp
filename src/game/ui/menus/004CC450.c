#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct Page {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    u8 pad1C[0x48];
} Page;

extern Page item_select_screens[];
extern s32 item_select_gui;
extern s32 D_003D2738[];
extern u8 D_001CDDF0[];
extern u8 D_001CDAB8[];
extern char D_0021FA90[];
extern s32 gui_context_current(void);
extern void func_00501638(s32 *, s32, s32);
extern void func_00505B70(s32, s32);
extern s32 func_00497848(s32);
extern void func_00501730(s32 *, s32, f32);
extern s32 ui_id_offset(s32 *, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text(s32, char *);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 func_00506408(s32, s32, s32, f32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 func_00499CA0(void *, s32);
extern s32 func_00506120(s32, s32);
extern void func_0049C248(s32, s32);

// Sets up a save-screen page: title texts, widget states and images.
// When the page field at 0x4 is negative it also sets one more image and
// clears two labels.
void func_004CC450(void)
{
    s32 ctx = gui_context_current();
    Page *p = &item_select_screens[ctx];
    s32 i;

    func_00501638(&item_select_gui, 0x22, -1);
    func_00505B70(0xF, item_select_gui);
    func_00501730(&item_select_gui, -1, func_00497848(ctx));
    gui_element_set_text(ui_id_offset(&item_select_gui, 0x24), text_get(0x2350));
    gui_element_set_text(ui_id_offset(&item_select_gui, 0x23), text_get(0x237A));
    gui_text_box_set_options(ui_id_offset(&item_select_gui, 0x26), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&item_select_gui, 0x26), 1);
    func_00506408(ui_id_offset(&item_select_gui, 0x26), 0xB4, 10, 0.00031f);
    for (i = 0; i < 12; i++) {
        gui_element_set_shadow(ui_id_offset(&item_select_gui, D_003D2738[i]), 1);
    }
    gui_element_set_image_index(ui_id_offset(&item_select_gui, 0x10), 1);
    p->x10 = func_00499CA0(D_001CDDF0 + 0xB8, -1);
    func_00506120(ui_id_offset(&item_select_gui, 0x10), p->x10);
    gui_element_set_image_index(ui_id_offset(&item_select_gui, 0xF), 1);
    if (p->x4 < 0) {
        p->xC = func_00499CA0(D_001CDDF0, -1);
        func_00506120(ui_id_offset(&item_select_gui, 0xF), p->xC);
        func_0049C248(ctx, 0);
        gui_element_set_text(ui_id_offset(&item_select_gui, 0x25), D_0021FA90);
        gui_element_set_text(ui_id_offset(&item_select_gui, 0x26), D_0021FA90);
    }
    p->x14 = func_00499CA0(D_001CDAB8 + 8, -1);
    gui_element_set_image_index(ui_id_offset(&item_select_gui, 1), 1);
    func_00506120(ui_id_offset(&item_select_gui, 1), p->x14);
    p->x18 = func_00499CA0(D_001CDAB8, -1);
    gui_element_set_image_index(ui_id_offset(&item_select_gui, 0xE), 1);
    func_00506120(ui_id_offset(&item_select_gui, 0xE), p->x18);
}
