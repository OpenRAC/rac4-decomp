#include "common.h"
#include "names/game.h"
void func_0049C290(s32, s32);
void func_0049C400(s32, s32, s32, s32, s32);
void func_0049D170(s32, s32, s32);
void func_0049D280(s32, s32);
void func_004A0BE8(void *, s32);
void func_004A0BF0(void *, s32, s32);
void func_004A1140(void *, void *, s32, void *, s32, s32);
void func_004A11F0(void *, void *);
s32 ui_id_offset(s32 *, s32);
void func_004C6070();
void func_004C7828();
s32 gui_context_current();
void gui_group_append_element(s32, s32);
extern s32 D_2218C8;
typedef struct { s32 f0; s32 f4; s32 f8; u8 fC; s32 f10; } Type1;
extern u8 D_30B9D8[];
extern void func_004C5B78(void);
extern void func_004C5BE8(void);
/* Builds the challenge list screen for the current context: creates the widgets, sets up the
   scrolling list with its row and selectable callbacks, and resets the menu record. */
void func_004C57C0(void) {
    s32 temp_s1_2;
    s32 context;
    s32 record_offset;
    u8 *menu;
    u8 *list;

    context = gui_context_current();
    record_offset = context * 0xB30;
    menu = record_offset + D_30B9D8;
    func_004C6070();
    func_004C7828();
    list = menu + 0xAB4;
    func_004A1140(list, menu + 0x64, 0x42, func_004C5BE8, 0x30, 1);
    gui_group_append_element(D_2218C8, *(s32 *)(list + 0x2C));
    func_004A11F0(list, &func_004C5B78);
    func_004A0BF0(list, ui_id_offset(&D_2218C8, 0xE), 1);
    func_004A0BE8(list, 1);
    func_0049D170(context, 0, ui_id_offset(&D_2218C8, 0xF));
    func_0049D280(context, 1);
    temp_s1_2 = D_2218C8;
    func_0049C400(context, 0, temp_s1_2, ui_id_offset(&D_2218C8, 0xF), 0);
    func_0049C290(context, 1);
    *(s32 *)(D_30B9D8 + record_offset + 0x10) = 7;
    ((Type1 *)menu)->f8 = 0;
    ((Type1 *)menu)->fC = 0;
    ((Type1 *)menu)->f0 = 0;
}
