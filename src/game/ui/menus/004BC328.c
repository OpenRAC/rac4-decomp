#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 pad10[0x11];
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24;
    u8 unk25;
    u8 pad26[0x10];
    s16 unk36;
} Type1;

extern s32 libc_sprintf(char *arg0, char *arg1, ...);
extern s32 text_get(s32);
extern void text_format_signed_number(void *, s32, s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void *func_004FBF90(s32, s32);
extern s32 gui_element_set_text(s32, void *);
extern void gui_element_set_color(s32, u32);

extern Type1 D_00171B40[];
extern char D_0021F918[];
extern s32 arena_menu_page;
extern char D_0030A630[];
extern char D_0030A648[];

char D_00221800[8] = {0};
char D_00221808[8] = {0};
char D_00221810[8] = {0};
char D_00221818[8] = {0};

/* Writes the player's two point totals, the selected item's name and four counts into the header
   of the challenge screen. */
void func_004BC328(void) {
    s32 name_text;
    s32 element;

    text_format_signed_number(D_0030A630, D_00171B40[0].unkC, 0);
    text_format_signed_number(D_0030A648, D_00171B40[0].unk0, 0);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x26), D_0030A630);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x24), D_0030A648);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x26), 0x80808080);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x24), 0x80808080);
    name_text = *(s32 *)((char *)func_004FBF90(5, D_00171B40[0].unk36) + 0x14);
    element = ui_id_offset(&arena_menu_page, 0x2A);
    gui_element_set_text(element, (void *)text_get(name_text));
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x2A), 0x80808080);
    libc_sprintf(D_00221800, D_0021F918, D_00171B40[0].unk23);
    libc_sprintf(D_00221808, D_0021F918, D_00171B40[0].unk21);
    libc_sprintf(D_00221810, D_0021F918, D_00171B40[0].unk24);
    libc_sprintf(D_00221818, D_0021F918, D_00171B40[0].unk25);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x18), D_00221800);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x19), D_00221808);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x1A), D_00221810);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x1B), D_00221818);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x18), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x19), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x1A), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x1B), 0x80D0D0D0);
}
