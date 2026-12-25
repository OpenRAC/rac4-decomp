#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Page {
    u8 pad0[0x10];
    s32 x10;
    s32 x14;
    u8 pad18[0x51C];
} Page;

typedef struct Colour {
    u8 pad0[0x8];
    s32 x8;
    u32 xC;
} Colour;

extern Page D_0030A6F0[];
extern s32 arena_menu_page;
extern char D_0030A600[];
extern u8 D_0021F939;
extern s32 current_level;
extern char D_0021F900[];
extern char D_0021F908[];
extern u8 D_001CDAC0[];
extern s32 gui_context_current(void);
extern void func_00501638(s32 *, s32, s32);
extern void func_00505B70(s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_text(s32, char *);
extern void gui_element_set_color(s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern Colour *func_004FBF78(s32);
extern s32 gui_element_set_image_index(s32, s32);
extern s32 gui_text_box_set_options(u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 func_00506408(s32, s32, s32, f32);
extern void func_004BC328(void);
extern s32 func_00499CA0(void *, s32);
extern s32 func_00506120(s32, s32);

// Sets up a menu page (same layout as func_004C8650): title, labels and
// colours, four coloured icons and two images.
void func_004BBC50(void)
{
    s32 ctx = gui_context_current();
    Page *p = &D_0030A6F0[ctx];
    Colour *c;

    func_00501638(&arena_menu_page, 0x2F, -1);
    func_00505B70(0xF, arena_menu_page);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x2C), D_0030A600);
    if ((!D_0021F939 && current_level == 15) || current_level == 35) {
        libc_sprintf(D_0030A600, D_0021F900, text_get(0x234F), text_get(0x2350));
    } else {
        libc_sprintf(D_0030A600, D_0021F908, text_get(0x2EE9), text_get(0x234F), text_get(0x2350));
    }
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x2C), 0x80808080);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x21), text_get(0x3009));
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x1F), text_get(0x300A));
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x22), text_get(0x300B));
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x1D), text_get(0x305A));
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x22), 0x80808080);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x1D), 0x80808080);
    gui_element_set_visible(ui_id_offset(&arena_menu_page, 0x10), 0);
    gui_element_set_visible(ui_id_offset(&arena_menu_page, 0x11), 0);
    gui_element_set_visible(ui_id_offset(&arena_menu_page, 0x12), 0);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x2B), text_get(0x300C));
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x23), text_get(0x300D));
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x27), text_get(0x2F07));
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x25), text_get(0x2F08));
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x2E), text_get(0x174));
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x2B), 0x80808080);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x27), 0x80808080);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x25), 0x80808080);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x23), 0x80808080);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x2E), 0x80808080);
    c = func_004FBF78(7);
    gui_element_set_image_index(ui_id_offset(&arena_menu_page, 0x13), c->x8);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x13), c->xC);
    c = func_004FBF78(8);
    gui_element_set_image_index(ui_id_offset(&arena_menu_page, 0x14), c->x8);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x14), c->xC);
    c = func_004FBF78(9);
    gui_element_set_image_index(ui_id_offset(&arena_menu_page, 0x15), c->x8);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x15), c->xC);
    c = func_004FBF78(10);
    gui_element_set_image_index(ui_id_offset(&arena_menu_page, 0x16), c->x8);
    gui_element_set_color(ui_id_offset(&arena_menu_page, 0x16), c->xC);
    gui_text_box_set_options(ui_id_offset(&arena_menu_page, 0x30), 1, 1, 1, 0, 0, 0, 0, 0);
    gui_element_set_shadow(ui_id_offset(&arena_menu_page, 0x30), 1);
    func_00506408(ui_id_offset(&arena_menu_page, 0x30), 0xB4, 10, 0.00031f);
    func_004BC328();
    gui_element_set_visible(ui_id_offset(&arena_menu_page, 0x30), 0);
    gui_element_set_visible(ui_id_offset(&arena_menu_page, 0x28), 0);
    gui_element_set_visible(ui_id_offset(&arena_menu_page, 0x20), 0);
    p->x10 = func_00499CA0(D_001CDAC0, -1);
    gui_element_set_image_index(ui_id_offset(&arena_menu_page, 0xC), 1);
    func_00506120(ui_id_offset(&arena_menu_page, 0xC), p->x10);
    p->x14 = func_00499CA0(D_001CDAC0 - 8, -1);
    gui_element_set_image_index(ui_id_offset(&arena_menu_page, 0xD), 1);
    func_00506120(ui_id_offset(&arena_menu_page, 0xD), p->x14);
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x34), text_get(0x350F));
    gui_element_set_text(ui_id_offset(&arena_menu_page, 0x35), text_get(0x350E));
}
