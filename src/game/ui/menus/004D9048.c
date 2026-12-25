#include "common.h"
#include "names/core.h"
#include "names/game.h"

typedef struct State {
    u8 prefix[0x10];
    u32 first;
    u32 second;
} State;

extern u8 D_00321140[];
extern char D_00321110[];
extern const char D_0021FC48[];
extern u8 D_001CDAB8[];
extern s32 D_00221B48;
extern s32 gui_context_current(void);
extern s32 func_00501638(s32 *, s32 templateId, s32 context);
extern s32 func_00505B70(s32 type, s32 group);
extern const char *text_get(s32 id);
extern s32 libc_sprintf(char *destination, const char *format, ...);
extern s32 ui_id_offset(s32 *group, s32 index);
extern s32 gui_element_set_text(s32 handle, const char *text);
extern u32 func_00499CA0(void *descriptor, s32 sector);
extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern s32 func_00506120(u32 handle, u32 resource);
extern s32 gui_text_box_set_options(u32 handle, s32 a, s32 b, s32 c, s32 d,
                         s32 e, s32 f, s32 g, s32 h);
extern s32 gui_element_set_shadow(u32 handle, s32 enabled);
extern s32 func_00506408(u32 handle, s32 angle, s32 steps, f32 rate);

/* Instantiates layout 0x34 for the description screen, sets its title, prompts and two pictures,
   and sets up its scrolling text box. */
void func_004D9048(void)
{
    s32 player = gui_context_current();
    State *page = (State *)((u32)D_00321140 + (u32)player * 0x114u);
    char *destination;
    const char *format;
    const char *first;
    const char *second;
    s32 handle;
    u32 descriptor;

    func_00501638(&D_00221B48, 0x34, -1);
    func_00505B70(15, D_00221B48);
    destination = D_00321110;
    format = D_0021FC48;
    first = text_get(0x3265);
    second = text_get(0x2350);
    libc_sprintf(destination, format, first, second);
    gui_element_set_text(ui_id_offset(&D_00221B48, 8), destination);
    handle = ui_id_offset(&D_00221B48, 7);
    gui_element_set_text(handle, text_get(0x3264));
    descriptor = (u32)D_001CDAB8;
    page->first = func_00499CA0((void *)descriptor, -1);
    gui_element_set_image_index(ui_id_offset(&D_00221B48, 1), 1);
    func_00506120(ui_id_offset(&D_00221B48, 1), page->first);
    page->second = func_00499CA0((void *)(descriptor + 0x6F0u), -1);
    gui_element_set_image_index(ui_id_offset(&D_00221B48, 0), 1);
    func_00506120(ui_id_offset(&D_00221B48, 0), page->second);
    gui_element_set_image_index(ui_id_offset(&D_00221B48, 2), 1);
    gui_text_box_set_options(ui_id_offset(&D_00221B48, 6), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&D_00221B48, 6), 1);
    func_00506408(ui_id_offset(&D_00221B48, 6), 360, 10, 0.00031f);
}
