#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
} EntryInfo;

typedef struct {
    s32 f0;
    s32 f4;
    EntryInfo *f8;
    s32 fC;
    s32 f10;
    s32 f14;
} MenuEntry;

typedef struct {
    u8 pad0[0x34];
    MenuEntry *f34;
    u8 pad38[0x18];
    s32 f50;
    s32 f54;
} Selection;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0xAB4 - 0x14];
    Selection fAB4;
    u8 padB0C[0x20];
    s32 fB2C;
} MenuPage;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} MenuItem;

extern const char *func_0045E850(s32);
extern s32 func_0046BBF0(s32, s32);
extern s32 func_0046B3B8(s32, s32);
extern void text_format_signed_number(void *, s32, s32);
extern void func_00498C98(void *arg0);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 func_004FBFD0(void *dst, s32 a, s32 b, s32 force);
extern s32 gui_element_set_visible(u32, s32);
extern s32 gui_element_set_text(s32, u32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 gui_context_current(void);
extern void *func_0054A998(s32 arg0);
extern s32 func_0054AB08(s32 arg0, s32 arg1);

extern s32 D_0021FAA8[2];
extern s32 D_002218C8;
extern char D_0030B900[];
extern char D_0030B930[];
extern MenuPage challenge_menus[];

static inline MenuEntry *selectedEntry(Selection *s)
{
    if (s->f54 < 0)
        return 0;
    return &s->f34[s->f54];
}

/* Fills the detail panel for the selected challenge: description, two formatted values and up to
   two reward entries, then clears flag bit 1. */
void func_004C7BF8(void)
{
    s32 context = gui_context_current();
    MenuPage *menu = &challenge_menus[context];
    MenuItem rewards[2];

    Selection *list = &menu->fAB4;

    if (list->f50 > 0) {
        MenuEntry *entry;
        EntryInfo *data;
        s32 i;
        entry = selectedEntry(list);
        data = entry->f8;
        i = 0;
        if (data != 0) {
            s32 *widget_ids = D_0021FAA8;
            s32 *descriptor;
            s32 a, b, reward_count;
            descriptor = func_0054A998(func_0054AB08(menu->fB2C, data->f4));
            gui_element_set_text(ui_id_offset(&D_002218C8, 0x30), (u32)func_0045E850(descriptor[3]));
            gui_element_set_visible(ui_id_offset(&D_002218C8, 0x30), 1);
            a = func_0046BBF0(menu->fB2C, data->f4);
            b = func_0046B3B8(menu->fB2C, data->f4);
            text_format_signed_number(D_0030B900, a, 0);
            text_format_signed_number(D_0030B930, b, 0);
            gui_element_set_text(ui_id_offset(&D_002218C8, 0x28), (u32)D_0030B900);
            gui_element_set_text(ui_id_offset(&D_002218C8, 0x20), (u32)D_0030B930);
            gui_element_set_text(ui_id_offset(&D_002218C8, 0x31), (u32)func_0045E850(0x300F));
            gui_element_set_text(ui_id_offset(&D_002218C8, 0x32), (u32)func_0045E850(0x3010));
            gui_element_set_visible(ui_id_offset(&D_002218C8, 0x28), 1);
            gui_element_set_visible(ui_id_offset(&D_002218C8, 0x20), 1);
            reward_count = func_004FBFD0(rewards, menu->fB2C, data->f4, 0);
            for (i = 0; i < 2; i++) {
                func_00498C98(&rewards[i]);
                gui_element_set_visible(ui_id_offset(&D_002218C8, *widget_ids), i < reward_count);
                gui_element_set_image_index(ui_id_offset(&D_002218C8, *widget_ids), rewards[i].f8);
                gui_element_set_color(ui_id_offset(&D_002218C8, *widget_ids), rewards[i].fC);
                widget_ids++;
            }
        }
    }
    challenge_menus[context].f10 &= ~2;
}
