#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct Entry {
    u8 pad[0x150];
    s32 f150;
    s32 f154;
    u8 tail[0x10];
} Entry;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern char *text_get(s32);
extern s32 func_00497848(u32 i);
extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_00501638(s32 *group, s32 type, s32 owner);
extern void func_00501730(s32 *group, s32 a, f32 value);
extern s32 gui_element_set_text(u32, const char *);
extern void gui_element_set_color(s32, s32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern s32 func_00505B70(s32 index, s32 handle);
extern s32 func_00506120(u32 id, u32 value);

extern s8 D_0021FC88[];
extern s32 D_001CDAB8[];
extern s32 D_00221B88;
extern s8 D_00322F98[];
extern Entry D_00322FC8[];

/* Instantiates layout 0x39 for the model viewer, sets its labels and prompts and requests its
   pictures. */
void func_004DBEC0(void) {
    s32 player;
    Entry *page;
    char *a;
    s32 widget;
    s8 *dst;
    s8 *fmt;

    player = gui_context_current();
    page = &D_00322FC8[player];
    func_00501638(&D_00221B88, 0x39, -1);
    func_00505B70(0xF, D_00221B88);
    func_00501730(&D_00221B88, -1, (f32)func_00497848(player));
    dst = D_00322F98;
    fmt = D_0021FC88;
    a = text_get(0x3265);
    libc_sprintf(dst, fmt, a, text_get(0x2350));
    widget = ui_id_offset(&D_00221B88, 6);
    gui_element_set_text(widget, text_get(0x2350));
    gui_element_set_color(ui_id_offset(&D_00221B88, 6), 0x80808080);
    widget = ui_id_offset(&D_00221B88, 5);
    gui_element_set_text(widget, text_get(0x3273));
    gui_element_set_color(ui_id_offset(&D_00221B88, 5), 0x80808080);
    widget = ui_id_offset(&D_00221B88, 0xB);
    gui_element_set_text(widget, text_get(0x3240));
    widget = ui_id_offset(&D_00221B88, 0xF);
    gui_element_set_text(widget, text_get(0x3241));
    widget = ui_id_offset(&D_00221B88, 0xD);
    gui_element_set_text(widget, text_get(0x3242));
    widget = ui_id_offset(&D_00221B88, 0xE);
    gui_element_set_text(widget, text_get(0x3243));
    page->f154 = func_00499CA0(D_001CDAB8, -1);
    gui_element_set_image_index(ui_id_offset(&D_00221B88, 3), 1);
    func_00506120(ui_id_offset(&D_00221B88, 3), page->f154);
    page->f150 = func_00499CA0(D_001CDAB8 + 2, -1);
    gui_element_set_image_index(ui_id_offset(&D_00221B88, 1), 1);
    func_00506120(ui_id_offset(&D_00221B88, 1), page->f150);
    gui_element_set_image_index(ui_id_offset(&D_00221B88, 4), 1);
}
