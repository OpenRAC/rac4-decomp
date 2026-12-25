#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern void text_format_signed_number(void *, s32, s32);
extern s32 func_00499CA0(void *, s32);
extern void func_0049C400(s32, s32, s32, s32, s32);
extern void func_0049D170(s32, s32, s32);
extern void func_0049D280(s32, s32);
extern s32 func_004A0BE8(void *arg0, s8 arg1);
extern void func_004A0BF0(s32, s32, s64);
extern void func_004A1140(void *, void *, s32, void *, s32, s32);
extern void func_004A11F0(void *, void *);
extern s32 ui_id_offset(void *, s32);
extern void func_004C9340(void);
extern void gui_element_set_image_index(s32, u16);
extern void gui_group_append_element(s32, s32);
extern s32 func_00506120(s32, s32);
extern s32 D_00171B40[];
extern u8 D_001CDAC0[];
extern s32 D_002218D8;
extern u8 vendor_menu[];
extern void func_004C8830(void);
extern void func_004C9208(void);
/* Builds the shop screen: creates its widgets and item list, shows the bolt count and loads four
   images. */
void func_004C8428(void) {
    u8 *temp_s2;
    u8 *base;
    s32 temp_s0_2;
    u8 *list;

    *(s32 *)(vendor_menu + 0x0) = 0;
    list = vendor_menu + 0x130C;
    func_004C9340();
    gui_element_set_image_index(ui_id_offset(&D_002218D8, 4), 1);
    func_004A1140(list, vendor_menu + 0xD0C, 0x40, func_004C8830, 0x2C, 1);
    func_004A11F0(list, &func_004C9208);
    func_004A0BF0((s32)list, ui_id_offset(&D_002218D8, 0xF), 0);
    func_004A0BE8(list, 1);
    gui_group_append_element(D_002218D8, *(s32 *)(list + 0x2C));
    func_0049D170(0, 0, ui_id_offset(&D_002218D8, 0x10));
    func_0049D280(0, 1);
    temp_s0_2 = D_002218D8;
    func_0049C400(0, 0, temp_s0_2, ui_id_offset(&D_002218D8, 0x10), 0);
    *(s32 *)(vendor_menu + 0x1388) = (s32) D_00171B40[0];
    text_format_signed_number(vendor_menu + 0x1378, D_00171B40[0], 0);
    base = D_001CDAC0;
    temp_s2 = base + 0x70;
    *(s32 *)(vendor_menu + 0x1390) = func_00499CA0(base, -1);
    gui_element_set_image_index(ui_id_offset(&D_002218D8, 2), 1);
    func_00506120(ui_id_offset(&D_002218D8, 2), *(s32 *)(vendor_menu + 0x1390));
    *(s32 *)(vendor_menu + 0x1394) = func_00499CA0(base - 8, -1);
    gui_element_set_image_index(ui_id_offset(&D_002218D8, 1), 1);
    func_00506120(ui_id_offset(&D_002218D8, 1), *(s32 *)(vendor_menu + 0x1394));
    *(s32 *)(vendor_menu + 0x1398) = func_00499CA0(temp_s2, -1);
    gui_element_set_image_index(ui_id_offset(&D_002218D8, 0xA), 1);
    func_00506120(ui_id_offset(&D_002218D8, 0xA), *(s32 *)(vendor_menu + 0x1398));
    *(s32 *)(vendor_menu + 0x139C) = func_00499CA0(temp_s2, -1);
    gui_element_set_image_index(ui_id_offset(&D_002218D8, 9), 1);
    func_00506120(ui_id_offset(&D_002218D8, 9), *(s32 *)(vendor_menu + 0x139C));
    vendor_menu[0x13AA] = 0;
    *(s32 *)(vendor_menu + 0x4) = 7;
}
