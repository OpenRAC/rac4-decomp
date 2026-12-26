#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2C];
    s32 element;
    u8 pad30[0x20];
    s32 row_count;
} UiList;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14[0x960];
    UiList unk974;
    u8 pad[0x9E0 - 0x974 - sizeof(UiList)];
} Type1;

typedef struct {
    u8 pad[0x30];
    s32 text_id;
} HelpLogRow;

extern s32 text_get(s32);
extern u32 asset_cache_request(void *descriptor, s32 sectorBase);
extern void ui_boxes_set_count(s32 param, s32 count);
extern void ui_box_attach_before(s32 slot, s32 offset, s32 param_a, s32 param_b, s32 mode);
extern void ui_window_set_rect_from_element(s32 param_a, s32 param_b, s32 source);
extern void ui_windows_set_count(s32 player, s32 count);
extern void ui_anim_set_visible(void *arg0, s8 arg1);
extern void ui_anim_set_rect_from_element(void *param_a, s32 source, s32 param_b);
extern void ui_list_init_with_callback(void *arg0, void *arg1, s32 arg2, void *arg3, s32 arg4, s32 arg5);
extern void ui_list_set_selected(void *, s32);
extern void ui_list_insert_row(void *, void *, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004CF6C0(s32 arg0);
extern void help_log_copy_row_text(s32, void *, s32);
extern void help_log_init_widgets(void);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 gui_group_append_element(u32 id, s32 amount);
extern s32 gui_image_set_source(u32 id, u32 value);
extern void help_log_draw_row(void);

extern s32 help_log_count;
extern u8 D_001CDAF0[];
extern u16 help_log_text_ids[];
extern s32 help_log_gui;
extern Type1 help_log_screens[];
extern HelpLogRow help_log_rows[];

/* Builds the current player's help log: walks the stored message text ids from newest to oldest,
   skips two fixed ids and duplicates, and adds a row for each. */
void help_log_open(void) {
    s32 player;
    Type1 *p;
    s32 i;
    s32 text_id;
    s32 str;
    u8 *desc;
    UiList *list;
    UiList *q;
    s32 g;

    player = gui_context_current();
    p = &help_log_screens[player];
    help_log_init_widgets();
    list = &p->unk974;
    p->unk0 = 1;
    p->unk4 = 0;
    ui_list_init_with_callback(list, p->unk14, 100, help_log_draw_row, 30, 1);
    gui_group_append_element(help_log_gui, list->element);
    ui_anim_set_rect_from_element(list, ui_id_offset(&help_log_gui, 9), 1);
    ui_anim_set_visible(list, 1);
    ui_window_set_rect_from_element(player, 0, ui_id_offset(&help_log_gui, 10));
    ui_windows_set_count(player, 1);
    g = help_log_gui;
    ui_box_attach_before(player, 0, g, ui_id_offset(&help_log_gui, 10), 0);
    ui_boxes_set_count(player, 1);
    for (i = help_log_count - 1; i >= 0; i--) {
        if (help_log_text_ids[i] != 0x28F6 && help_log_text_ids[i] != 0x28F8) {
            str = text_get(help_log_text_ids[i]);
            if (func_004CF6C0(str) == 0) {
                ui_list_insert_row(&p->unk974, &help_log_rows[i], -1);
                help_log_copy_row_text(str, &help_log_rows[i], 0x30);
                help_log_rows[i].text_id = help_log_text_ids[i];
            }
        }
    }
    q = &p->unk974;
    if (q->row_count > 0) {
        ui_list_set_selected(q, 0);
    }
    desc = D_001CDAF0;
    p->unkC = asset_cache_request(desc, -1);
    gui_element_set_image_index(ui_id_offset(&help_log_gui, 7), 1);
    gui_image_set_source(ui_id_offset(&help_log_gui, 7), p->unkC);
    p->unk10 = asset_cache_request(desc - 0x38, -1);
    gui_element_set_image_index(ui_id_offset(&help_log_gui, 1), 1);
    gui_image_set_source(ui_id_offset(&help_log_gui, 1), p->unk10);
    p->unk8 = 7;
}
