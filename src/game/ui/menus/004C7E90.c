#include "common.h"
#include "names/core.h"
#include "names/game.h"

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

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type2;

extern s32 libc_sprintf(char *arg0, char *arg1, ...);
extern s32 text_get(s32);
extern void text_format_signed_number(void *, s32, s32);
extern void func_00498C98(void *);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(s32, void *);
extern void gui_element_set_color(s32, u32);

extern Type1 D_00171B40[];
extern char D_0021FA00[];
extern s32 D_002218C8;
extern char D_0030B990[];
extern char D_0030B9A8[];
extern Type2 D_0030B9C0;

char D_002218A8[8] = {0};
char D_002218B0[8] = {0};
char D_002218B8[8] = {0};
char D_002218C0[8] = {0};

/* Fills the header texts from the player record at D_00171B40: two formatted totals, a name
   looked up from the halfword at 0x36 and four small counts. */
void func_004C7E90(void) {
    s32 widget;

    text_format_signed_number(D_0030B990, D_00171B40[0].unkC, 0);
    text_format_signed_number(D_0030B9A8, D_00171B40[0].unk0, 0);
    gui_element_set_text(ui_id_offset(&D_002218C8, 0x26), D_0030B990);
    gui_element_set_text(ui_id_offset(&D_002218C8, 0x24), D_0030B9A8);
    gui_element_set_color(ui_id_offset(&D_002218C8, 0x26), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&D_002218C8, 0x24), 0x80D0D0D0);
    D_0030B9C0.f0 = 5;
    D_0030B9C0.f4 = D_00171B40[0].unk36;
    func_00498C98(&D_0030B9C0);
    widget = ui_id_offset(&D_002218C8, 0x2A);
    gui_element_set_text(widget, (void *)text_get(D_0030B9C0.f14));
    gui_element_set_color(ui_id_offset(&D_002218C8, 0x2A), 0x80D0D0D0);
    libc_sprintf(D_002218A8, D_0021FA00, D_00171B40[0].unk23);
    libc_sprintf(D_002218B0, D_0021FA00, D_00171B40[0].unk21);
    libc_sprintf(D_002218B8, D_0021FA00, D_00171B40[0].unk24);
    libc_sprintf(D_002218C0, D_0021FA00, D_00171B40[0].unk25);
    gui_element_set_text(ui_id_offset(&D_002218C8, 0x18), D_002218A8);
    gui_element_set_text(ui_id_offset(&D_002218C8, 0x19), D_002218B0);
    gui_element_set_text(ui_id_offset(&D_002218C8, 0x1A), D_002218B8);
    gui_element_set_text(ui_id_offset(&D_002218C8, 0x1B), D_002218C0);
    gui_element_set_color(ui_id_offset(&D_002218C8, 0x18), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&D_002218C8, 0x19), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&D_002218C8, 0x1A), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&D_002218C8, 0x1B), 0x80D0D0D0);
}
