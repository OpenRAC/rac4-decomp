#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern s32 gui_element_get_size(s32 handle, float *a, float *b);
extern s32 gui_element_set_visible(u32 id, s32 enabled);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 gui_element_set_color(s32 handle, u32 value);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_element_set_size(u32 id, f32 a, f32 b);
extern s32 gui_context_current(void);
extern s32 func_00505B70(s32 index, s32 handle);
extern s32 func_00506120(u32 id, u32 value);
extern s32 current_challenge_index;
extern s8 D_0021F950[];
extern s8 D_0021F958[];
extern u8 D_1CDAC0[];
extern s32 D_221860;
extern s8 D_30B088[];
extern u8 D_30B358[];

/* Creates the star map page: header text, prompts, images and the sizes of its elements scaled
   by the record's +0x10 value. */
void func_004BE3A0(void) {
    f32 width;
    f32 height;
    u8 *menu;
    s32 element;
    f32 scale;

    menu = D_30B358 + (gui_context_current() * 0x258);
    func_00501638(&D_221860, 0x31, -1);
    func_00505B70(0xF, D_221860);
    gui_element_set_text(ui_id_offset(&D_221860, 0x11), (u32)D_30B088);
    if (current_challenge_index == -1) {
        s8 *fmt1 = D_0021F950;
        s32 a1 = text_get(0x2EE9);
        libc_sprintf(D_30B088, fmt1, a1, text_get(0x234F));
    } else {
        s8 *fmt2 = D_0021F958;
        s32 b1 = text_get(0x2EE9);
        s32 b2 = text_get(0x234F);
        s32 b3 = text_get(0x2350);
        libc_sprintf(D_30B088, fmt2, b1, b2, b3);
    }
    gui_element_set_color(ui_id_offset(&D_221860, 0x11), 0x80808080);
    element = ui_id_offset(&D_221860, 0x12);
    gui_element_set_text(element, text_get(0x2EF1));
    element = ui_id_offset(&D_221860, 0x10);
    gui_element_set_text(element, text_get(0x111));
    gui_element_set_color(ui_id_offset(&D_221860, 0x10), 0x80808080);
    gui_element_set_image_index(ui_id_offset(&D_221860, 9), 1);
    gui_element_set_image_index(ui_id_offset(&D_221860, 0xB), 1);
    gui_element_set_image_index(ui_id_offset(&D_221860, 0x1A), 0x754B);
    gui_element_set_color(ui_id_offset(&D_221860, 0x1A), 0x80808080);
    element = ui_id_offset(&D_221860, 0x1B);
    gui_element_set_text(element, text_get(0x2EEB));
    scale = *(f32 *)(menu + 0x10);
    width = 0.0f;
    height = 0.0f;
    element = ui_id_offset(&D_221860, 0x1C);
    gui_element_set_text(element, text_get(0x2EEC));
    element = ui_id_offset(&D_221860, 0x20);
    gui_element_set_text(element, text_get(0x2EED));
    gui_element_get_size(ui_id_offset(&D_221860, 0x1C), &width, &height);
    gui_element_set_size(ui_id_offset(&D_221860, 0x1C), scale * width, scale * height);
    gui_element_get_size(ui_id_offset(&D_221860, 0x1D), &width, &height);
    gui_element_set_size(ui_id_offset(&D_221860, 0x1D), scale * width, scale * height);
    gui_element_get_size(ui_id_offset(&D_221860, 0x20), &width, &height);
    gui_element_set_size(ui_id_offset(&D_221860, 0x20), scale * width, scale * height);
    gui_element_get_size(ui_id_offset(&D_221860, 0x21), &width, &height);
    gui_element_set_size(ui_id_offset(&D_221860, 0x21), scale * width, scale * height);
    element = ui_id_offset(&D_221860, 0x28);
    gui_element_set_text(element, text_get(0x2EF8));
    gui_element_set_visible(ui_id_offset(&D_221860, 0x28), 0);
    *(s32 *)(menu + 0x1C) = func_00499CA0(D_1CDAC0, -1);
    gui_element_set_image_index(ui_id_offset(&D_221860, 7), 1);
    func_00506120(ui_id_offset(&D_221860, 7), *(s32 *)(menu + 0x1C));
    *(s32 *)(menu + 0x20) = func_00499CA0(D_1CDAC0 - 8, -1);
    gui_element_set_image_index(ui_id_offset(&D_221860, 6), 1);
    func_00506120(ui_id_offset(&D_221860, 6), *(s32 *)(menu + 0x20));
    gui_element_set_visible(ui_id_offset(&D_221860, 0x17), 0);
}
