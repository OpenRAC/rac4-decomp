#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Entry;

extern s32 func_00499CA0(void *, s32);
extern void func_0049C290(s32, s32);
extern void func_0049C400(s32, s32, s32, s32, s32);
extern void func_0049D280(s32, s32);
extern void func_004A0BE8(void *, s8);
extern void func_004A0BF0(void *, s32, s32);
extern void func_004A1140(void *, void *, s32, void *, s32, s32);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern s32 ui_id_offset(s32 *, s32);
extern void func_004D1B00(void);
extern void func_004D1EF8(void);
extern s32 gui_context_current(void);
extern s32 gui_group_append_element(s32, s32);
extern s32 func_00506120(s32, s32);
extern void func_0049D170(s32, s32, s32);
extern s32 func_004D2058(s32);
extern s32 func_004D2070(s32);
extern s32 func_004D2088(s32);
extern s32 gui_element_set_image_index(s32, s32);

extern u8 D_001CDAF8[];
extern s32 picture_list_gui;
extern u8 picture_list_screens[];
extern Entry D_0031B5C0[];

/* Builds the nine-entry menu list of the current screen and caches the textures it draws. */
void func_004D1708(void)
{
    s32 i;
    s32 index;
    s32 *state;
    u8 *obj;
    Entry *e;
    s32 key;
    u8 *p;

    i = 0;
    index = gui_context_current();
    state = (s32 *)(picture_list_screens + index * 0x15C);
    func_004D1EF8();
    obj = (u8 *)state + 0xF0;
    state[0] = 1;
    state[1] = 0;
    func_004A1140(obj, state + 6, 9, func_004D1B00, 0x27, 1);
    gui_group_append_element(picture_list_gui, *(s32 *)(obj + 0x2C));
    func_004A0BF0(obj, ui_id_offset(&picture_list_gui, 0xA), 1);
    func_004A0BE8(obj, 1);
    func_0049D170(index, 0, ui_id_offset(&picture_list_gui, 0xD));
    func_0049D280(index, 1);
    key = picture_list_gui;
    func_0049C400(index, 0, key, ui_id_offset(&picture_list_gui, 0xD), 0);
    func_0049C290(index, 1);
    e = D_0031B5C0;
    do {
        ui_list_insert_row((u8 *)state + 0xF0, e, -1);
        e->f4 = func_004D2058(i);
        e->f8 = func_004D2070(i);
        e->fC = func_004D2088(i);
        i++;
        e++;
    } while (i < 9);
    p = (u8 *)state + 0xF0;
    if (*(s32 *)(p + 0x50) > 0) {
        ui_list_set_selected(p, 0);
    }
    state[3] = func_00499CA0(D_001CDAF8, -1);
    gui_element_set_image_index(ui_id_offset(&picture_list_gui, 4), 1);
    func_00506120(ui_id_offset(&picture_list_gui, 4), state[3]);
    gui_element_set_image_index(ui_id_offset(&picture_list_gui, 0xB), 1);
    state[5] = func_00499CA0(D_001CDAF8 - 0x40, -1);
    gui_element_set_image_index(ui_id_offset(&picture_list_gui, 1), 1);
    func_00506120(ui_id_offset(&picture_list_gui, 1), state[5]);
    state[2] = 7;
}
