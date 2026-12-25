/* cflags: -G16 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x50];
    s32 entries;
} List;

typedef struct {
    s32 phase;
    s32 selected;
    s32 count;
    s32 first;
    s32 second;
    s32 third;
    u8 pad18[0x120];
    List list;
    u8 pad18C[0x18];
} Screen;

extern s32 D_002219A0;
extern u8 D_001CDAD8[];
extern Screen cheat_menu_screens[];
extern u8 cheat_values[14];
extern u8 D_0021DE40[14];

extern s32 gui_context_current(void);
extern void func_004D0EA8(void);
extern s32 ui_id_offset(s32 *group, s32 index);
extern void func_0049D170(s32 context, s32 index, s32 handle);
extern void func_0049D280(s32 context, s32 count);
extern void func_0049C400(s32 context, s32 index, s32 group, s32 handle, s32 mode);
extern void func_0049C290(s32 context, s32 count);
extern void ui_list_set_selected(List *, s32);
extern s32 func_00499CA0(void *descriptor, s32 owner);
extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern s32 func_00506120(u32 handle, u32 resource);

/* Redraws a list that has entries. */
static __inline__ void refresh(List *list) {
    if (list->entries > 0) {
        ui_list_set_selected(list, 0);
    }
}

/* Sets up the screen of the current context: its menu widgets, its pictures and a copy of the default names. */
void func_004D01E8(void) {
    s32 context = gui_context_current();
    Screen *screen = &cheat_menu_screens[context];
    u8 *descriptor;
    s32 group;
    s32 i;
    u8 *dst;
    u8 *src;

    func_004D0EA8();
    screen->phase = 1;
    screen->selected = 0;
    func_0049D170(context, 0, ui_id_offset(&D_002219A0, 0xA));
    func_0049D280(context, 1);
    group = D_002219A0;
    func_0049C400(context, 0, group, ui_id_offset(&D_002219A0, 0xA), 0);
    func_0049C290(context, 1);
    refresh(&screen->list);
    descriptor = D_001CDAD8;
    screen->first = func_00499CA0(descriptor, -1);
    descriptor += 8;
    gui_element_set_image_index(ui_id_offset(&D_002219A0, 2), 1);
    func_00506120(ui_id_offset(&D_002219A0, 2), screen->first);
    screen->second = func_00499CA0(descriptor, -1);
    gui_element_set_image_index(ui_id_offset(&D_002219A0, 7), 1);
    func_00506120(ui_id_offset(&D_002219A0, 7), screen->second);
    screen->third = func_00499CA0(descriptor - 0x28, -1);
    gui_element_set_image_index(ui_id_offset(&D_002219A0, 1), 1);
    func_00506120(ui_id_offset(&D_002219A0, 1), screen->third);
    screen->count = 7;
    dst = D_0021DE40;
    i = 13;
    src = cheat_values;
    do {
        *dst++ = *src++;
    } while (--i != -1);
}
