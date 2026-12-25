#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s8 f0;
    s32 f4;
    s32 f8;
} TipRow;

extern s32 func_0045CB50(void);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_0049C400(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void func_0049D170(s32 param_a, s32 param_b, s32 source);
extern void func_0049D280(s32 player, s32 count);
extern void func_004A0BE8(void *arg0, s8 arg1);
extern void func_004A0BF0(void *param_a, s32 source, s32 param_b);
extern void func_004A1140(void *arg0, void *arg1, s32 arg2, void *arg3, s32 arg4, s32 arg5);
extern void func_004A1170(void *arg0);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004CE2F8(void);
extern u32 func_004CE428(s32 i);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 func_00506120(u32 id, u32 value);
extern void func_004CDE00(void);

extern unsigned int tip_seen_bits[];
extern u8 D_001CDAE8[];
extern s32 tip_menu_gui;
extern u8 tip_menu_screens[];
extern TipRow D_0030F6C0[];

/* Builds the tip list of the current player: title widgets and a row for each of 21 tips that
   has been seen (or all, when func_0045CB50 says so), plus the pictures. */
void func_004CD978(void) {
    s32 i;
    s32 index;
    s32 *state;
    u8 *obj;
    u8 *p;
    unsigned int *bits;
    TipRow *e;
    s32 hit;
    s32 key;
    u32 tip_id;

    i = 0;
    index = gui_context_current();
    state = (s32 *)(tip_menu_screens + index * 0x280);
    func_004CE2F8();
    obj = (u8 *)state + 0x210;
    state[0] = 1;
    state[1] = 0;
    func_004A1140(obj, state + 6, 0x15, func_004CDE00, 0x1E, 1);
    hit = *(s32 *)(obj + 0x2C);
    gui_group_append_element(tip_menu_gui, hit);
    func_004A0BF0(obj, ui_id_offset(&tip_menu_gui, 9), 1);
    func_004A0BE8(obj, 1);
    func_0049D170(index, 0, ui_id_offset(&tip_menu_gui, 0xA));
    func_0049D280(index, 1);
    key = tip_menu_gui;
    func_0049C400(index, 0, key, ui_id_offset(&tip_menu_gui, 0xA), 0);
    func_004A1170(obj);
    bits = tip_seen_bits;
    e = D_0030F6C0;
    do {
        hit = 0;
        tip_id = func_004CE428(i);
        if ((bits[tip_id >> 5] & (1 << (tip_id & 0x1F))) || func_0045CB50() != 0) {
            hit = 1;
        }
        p = (u8 *)state + 0x210;
        if (hit) {
            ui_list_insert_row(p, e, -1);
            e->f8 = i;
            e->f4 = i;
            e->f0 = 0;
        }
        i++;
        e++;
    } while (i < 0x15);
    if (*(s32 *)(p + 0x50) > 0) {
        ui_list_set_selected(p, 0);
    }
    gui_element_set_image_index(ui_id_offset(&tip_menu_gui, 3), 1);
    state[4] = func_00499CA0(D_001CDAE8, -1);
    gui_element_set_image_index(ui_id_offset(&tip_menu_gui, 7), 1);
    func_00506120(ui_id_offset(&tip_menu_gui, 7), state[4]);
    state[5] = func_00499CA0(D_001CDAE8 - 0x30, -1);
    gui_element_set_image_index(ui_id_offset(&tip_menu_gui, 1), 1);
    func_00506120(ui_id_offset(&tip_menu_gui, 1), state[5]);
    state[2] = 7;
}
