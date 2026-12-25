#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 text_get(s32);
extern void func_00461E08(int arg0);
extern void func_00461E48(int arg0);
extern void func_0049BFC0(s32, s32, s32, f32, f32, f32, f32);
extern void func_004A13A0(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004DB1D8(s32);
extern s32 func_004FC518(void);
extern s32 gui_element_set_text(s32 handle, u32 value);
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern const char D_0021FC68[];
extern s32 D_00221B78;
extern u8 D_00321B98[];
extern u8 D_00322EA4[];

/* Shows the description of the highlighted entry, moves the highlight box, previews its skin on
   the matching character and clears dirty bit 2. */
void func_004DA740(void) {
    u8 *list;
    u8 *row;
    u8 *item;
    char *screen;
    s32 selected;
    s32 widget;
    f32 x, y, z, w;

    list = D_00322EA4;
    if (*(s32 *)(list + 0x50) != 0) {
        selected = *(s32 *)(list + 0x54);
        row = 0;
        if (selected >= 0) {
            row = (u8 *)*(s32 *)(list + 0x34) + selected * 0x18;
        }
        item = *(u8 **)(row + 8);
        if (func_004FC518() >= *(s32 *)(item + 8)) {
            widget = ui_id_offset(&D_00221B78, 0x17);
            gui_element_set_text(widget, text_get(*(s32 *)(item + 0xC)));
            widget = ui_id_offset(&D_00221B78, 0x12);
            gui_element_set_text(widget, text_get(*(s32 *)(item + 0x14)));
        } else {
            widget = ui_id_offset(&D_00221B78, 0x17);
            gui_element_set_text(widget, text_get(0x16F));
            widget = ui_id_offset(&D_00221B78, 0x12);
            gui_element_set_text(widget, text_get(0x16F));
        }
        func_004A13A0(D_00322EA4, &x, &y, &z, &w);
        func_0049BFC0(0, 0, 0, x, y, z, w);
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            if (*(s32 *)(D_00322EA4 + 0x94) == 0) {
                func_00461E08(*(s32 *)(item + 4));
            } else {
                func_00461E48(*(s32 *)(item + 4));
            }
        } else {
            func_00461E08(*(s32 *)(item + 4));
        }
        func_004DB1D8(*(s32 *)(item + 4));
    } else {
        widget = ui_id_offset(&D_00221B78, 0x12);
        gui_element_set_text(widget, text_get(0x2F29));
        gui_element_set_text(ui_id_offset(&D_00221B78, 0x17), (u32)D_0021FC68);
    }
    screen = D_00321B98;
    *(s32 *)(screen + 4) &= ~2;
}
