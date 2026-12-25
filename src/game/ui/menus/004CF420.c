#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2C];
    s32 unk2C;
    u8 pad30[0x20];
    s32 unk50;
} Type2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14[0x960];
    Type2 unk974;
    u8 pad[0x9E0 - 0x974 - sizeof(Type2)];
} Type1;

typedef struct {
    u8 pad[0x30];
    s32 unk30;
} Type3;

extern s32 text_get(s32);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern void func_0049C290(s32 param, s32 count);
extern void func_0049C400(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void func_0049D170(s32 param_a, s32 param_b, s32 source);
extern void func_0049D280(s32 player, s32 count);
extern void func_004A0BE8(void *arg0, s8 arg1);
extern void func_004A0BF0(void *param_a, s32 source, s32 param_b);
extern void func_004A1140(void *arg0, void *arg1, s32 arg2, void *arg3, s32 arg4, s32 arg5);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004CF6C0(s32 arg0);
extern void func_004CFAD8(s32, void *, s32);
extern void func_004CFD80(void);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 func_00506120(u32 id, u32 value);
extern void func_004CF860(void);

extern s32 help_log_count;
extern u8 D_001CDAF0[];
extern u16 help_log_text_ids[];
extern s32 help_log_gui;
extern Type1 help_log_screens[];
extern Type3 help_log_rows[];

/* Builds the current player's help log: walks the stored message text ids from newest to oldest,
   skips two fixed ids and duplicates, and adds a row for each. */
void func_004CF420(void) {
    s32 player;
    Type1 *p;
    s32 i;
    s32 text_id;
    s32 str;
    u8 *desc;
    Type2 *list;
    Type2 *q;
    s32 g;

    player = gui_context_current();
    p = &help_log_screens[player];
    func_004CFD80();
    list = &p->unk974;
    p->unk0 = 1;
    p->unk4 = 0;
    func_004A1140(list, p->unk14, 100, func_004CF860, 30, 1);
    gui_group_append_element(help_log_gui, list->unk2C);
    func_004A0BF0(list, ui_id_offset(&help_log_gui, 9), 1);
    func_004A0BE8(list, 1);
    func_0049D170(player, 0, ui_id_offset(&help_log_gui, 10));
    func_0049D280(player, 1);
    g = help_log_gui;
    func_0049C400(player, 0, g, ui_id_offset(&help_log_gui, 10), 0);
    func_0049C290(player, 1);
    for (i = help_log_count - 1; i >= 0; i--) {
        if (help_log_text_ids[i] != 0x28F6 && help_log_text_ids[i] != 0x28F8) {
            str = text_get(help_log_text_ids[i]);
            if (func_004CF6C0(str) == 0) {
                ui_list_insert_row(&p->unk974, &help_log_rows[i], -1);
                func_004CFAD8(str, &help_log_rows[i], 0x30);
                help_log_rows[i].unk30 = help_log_text_ids[i];
            }
        }
    }
    q = &p->unk974;
    if (q->unk50 > 0) {
        ui_list_set_selected(q, 0);
    }
    desc = D_001CDAF0;
    p->unkC = func_00499CA0(desc, -1);
    gui_element_set_image_index(ui_id_offset(&help_log_gui, 7), 1);
    func_00506120(ui_id_offset(&help_log_gui, 7), p->unkC);
    p->unk10 = func_00499CA0(desc - 0x38, -1);
    gui_element_set_image_index(ui_id_offset(&help_log_gui, 1), 1);
    func_00506120(ui_id_offset(&help_log_gui, 1), p->unk10);
    p->unk8 = 7;
}
